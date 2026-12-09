#pragma once
#include <imgui.h>
#include "../View.h"
#include "../LabCoreAPI.h"


namespace PH::LabCore::ImGuiext {

	//selects a view with the viewtype name
	inline LabCore::ViewID viewSelector(const char* label, LabCore::ViewID currentid, const char* viewtypename) {

		ViewInstance* current = getViewInstanceWithID(currentid);

		LabCore::ViewID selected = currentid;

		if (ImGui::BeginCombo(label, current ? current->name.getC_Str() : "select plotview")) {
			auto plotviews = getAllViewInstancesOfType(viewtypename);
			for (auto& p : plotviews) {
				if (ImGui::Selectable(p->name.getC_Str(), p->instanceid == currentid)) {
					selected = p->instanceid;
				}
			}
			Engine::ArrayList<ViewInstance*>::destroy(&plotviews);
			ImGui::EndCombo();
		}

		return selected;
	}

	inline bool32 dragReal64(const char* label, real64* v, real64 speed) {
		return ImGui::DragScalar(label, ImGuiDataType_Double, v, speed);
	}


}