#pragma once
#include <LabCore/LabCoreAPI.h>
#include <Engine/coreassets/Texture.h>
#include <labcore-scene/assets/scene.h>
#include "PlotCamera.h"

#ifdef LC_PLT_EXPORT
#define LC_PLT_API __declspec(dllexport)
#else
#define LC_PLT_API __declspec(dllimport)
#endif

using namespace PH;
using namespace PH::LabCore;

namespace PH::LabCorePLT {

	struct PlotView {
		struct Settings {
			Engine::String x_unit;
			Engine::String y_unit;

			//TODO (think about API for hovered and selected entity, should not be a requirement of a scene but shouldnt be only applicable to labcorePLT)
			entt::entity hovered;
			entt::entity selected;

			bool32 logx;
			bool32 logy;
		};

		static const char* getViewTypeName() {
			return "Plot view";
		}

		Engine::DynamicGPUBuffer<uint32> objectidreadbuffer;

		//the view that this view locks with;
		ViewID xlock;

		PlotCamera camera;

		Settings settings;


		bool32 dragging;
		Scene::Properties sceneproperties;

		Scene scene;

		Engine::ImGuiDisplay display;
	};

	//returns the plotviewsettings of the plot that is currently drawing
	LC_PLT_API PlotView::Settings* getCurrentPlotViewSettings();

	LabCore::ViewDescription createPlotViewDescription();

	inline glm::vec2 screenSpaceToWorldSpace(const glm::vec2& v, const glm::vec2& ws_viewportsize, const glm::vec2& ss_viewportsize) {
		return (v / ss_viewportsize) * ws_viewportsize;
	}

	inline glm::vec2 screenSpaceToWorldSpace(const glm::vec2& v, const Engine::Box2D& domain, const glm::vec2& ss_viewportsize) {
		glm::vec2 ws_viewportsize = { domain.right - domain.left, domain.top - domain.bottom };

		return (v / ss_viewportsize) * ws_viewportsize + domain.bottomleft;
	}
}