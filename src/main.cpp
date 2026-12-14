#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include "layers/ImportPopup.h"

using namespace geode::prelude;

// This hook adds a custom button
class $modify(MyEditorUI, EditorUI) {

	// Checks does there are selected objects. If so, creates ImportPopup
	void onImgToGD(CCObject*) {
		if(this->getSelectedObjects()->count() == 1) {
			auto importPopup = ImportPopup::create(this->getSelectedObjects());
			CCScene::get()->addChild(importPopup);
		} else {
			FLAlertLayer::create("Info", "You have to choose <cg>exactly one</c> object to be the down-left corner of the image!", "OK")->show();
		}
	}

	// Adds the button once EditorUI has finished building its menus.
	// In 2.2091 the Edit tab is a "dpad-move-node" holding an "edit-buttons" menu
	// (grid of 34 px steps: flip, rotate, scale, scale-xy, warp). The old m_editButtonBar is null now.
	bool init(LevelEditorLayer* editorLayer) {
		if (!EditorUI::init(editorLayer)) {
			return false;
		}

		auto* editButtons = typeinfo_cast<CCMenu*>(this->getChildByIDRecursive("edit-buttons"));
		if (!editButtons) {
			log::warn("Geometrize2GD: 'edit-buttons' menu not found, button skipped");
			return true;
		}

		// Creating custom button
		auto* btn = this->getSpriteButton("geometrize2gd.png"_spr, menu_selector(MyEditorUI::onImgToGD), nullptr, 0.9f);
		btn->setID("geometrize2gd-button"_spr);

		// Matching size and grid step of the neighbour buttons, placing it right after warp
		auto* warp = typeinfo_cast<CCMenuItemSpriteExtra*>(editButtons->getChildByID("warp-button"));
		auto* scaleXY = editButtons->getChildByID("scale-xy-button");
		if (warp) {
			float step = scaleXY ? warp->getPositionX() - scaleXY->getPositionX() : 34.f;
			float btnWidth = btn->getContentSize().width;
			if (btnWidth > 0.f) {
				btn->setScale(warp->getContentSize().width * warp->getScale() / btnWidth);
			}
			btn->setPosition({warp->getPositionX() + step, warp->getPositionY()});
		} else {
			log::warn("Geometrize2GD: 'warp-button' not found, using default position");
			btn->setPosition({117.f, 18.f});
		}

		editButtons->addChild(btn);
		return true;
	}
};
