#define GLM_FORCE_DEPTH_ZERO_TO_ONE

#include "PlotView.h"
#include <LabCore/LabCoreAPI.h>
#include <Engine/imgui/extensions.h>
#include <Engine/coreassets/Font.h>
#include "../components/Grid.h"
#include <LabCore/imgui/extensions.h>

using namespace PH::Platform;

namespace PH::LabCorePLT {

	typedef PlotView View;

	//the global plotview settings, are to be set by the plotview at the beginning of drawing the plot
	PlotView::Settings basesettings{};
	static PlotView::Settings* currentplotviewsettings = &basesettings;

	PlotView::Settings* getCurrentPlotViewSettings() {
		return currentplotviewsettings;
	}

	void drawRenderTest(View* view);

	void updateXlock(View* view) {
		//if there is an xlock view try to lock
		ViewInstance* xlock = LabCore::getViewInstanceWithID(view->xlock);
		if (xlock) {
			PlotView* xlockview = (PlotView*)xlock->instancedata;

			xlockview->settings.logx = view->settings.logx;

			xlockview->camera.domain.left = view->camera.domain.left;
			xlockview->camera.domain.right = view->camera.domain.right;
		}
	}

	static PH::bool32 updateView(View* view) {
		LabCore::setCurrentSceneProperties(&view->sceneproperties);

		if (view->dragging) {
			glm::vec2 deltass = Engine::Events::getDeltaMousePos();
			glm::vec2 deltaws = glm::inverse(glm::mat2(view->sceneproperties.cameraproperties.worldtoscreen)) * deltass;

			view->camera.domain = view->camera.domain + -1.0f * deltaws;
			if (!Engine::Events::isMouseButtonPressed(PH_LMBUTTON) || !LabCore::isViewFocussed()) {
				view->dragging = false;
			}

			updateXlock(view);
		}

		return true;
	}


	static PH::bool32 drawView(View* view) {

		LabCore::setCurrentSceneProperties(&view->sceneproperties);

		currentplotviewsettings = &view->settings;
		
		ImVec2 displaysize = ImGui::GetContentRegionAvail();
		view->display.viewport = { displaysize.x, displaysize.y };

		auto* renderer = LabCore::getRenderer2D();


		renderer->viewport.x = 0;
		renderer->viewport.y = 0;
		renderer->viewport.width = displaysize.x;
		renderer->viewport.height = displaysize.y;
		
		view->camera.view = getPlotCameraViewMatrix(view->camera);
		view->camera.proj = getPlotCameraProjectionMatrix(view->camera);
		view->sceneproperties.cameraproperties.domain = view->camera.domain;

		view->sceneproperties.cameraproperties.orthographic = true;
		view->sceneproperties.cameraproperties.view = view->camera.view;
		view->sceneproperties.cameraproperties.projection = view->camera.proj;
		view->sceneproperties.cameraproperties.worldtoscreen = getWorldToScreenSpace(view->camera, view->display.viewport);

		view->sceneproperties.renderproperties.viewportsize = view->display.viewport;

		renderer->beginGeometryPass(true, true);
		renderer->pushProjection(view->camera.proj);
		renderer->pushView(view->camera.view);

		for (const auto& desc : view->scene.scenecomponentdescriptions) {
			if (desc.drawComponents_) {
				desc.drawComponents_(&view->scene, &view->sceneproperties);
			}
		}

		renderer->endGeometryPass();

		glm::vec2 viewextent = LabCore::getViewSize();
		glm::vec2 viewmousepos = LabCore::getViewMousePos();
		

		//output the objectid to the readbuffer
		if (LabCore::isViewHovered()) {
			renderer->outputID(&view->objectidreadbuffer, { 1, 1, 1 }, { Base::clamp((int32)viewmousepos.x, 0, (int32)viewextent.x), Base::clamp((int32)(viewextent.y - viewmousepos.y), 0, (int32)viewextent.y), 0 });
		}

		renderer->output(&view->display);
		view->settings.hovered = (entt::entity)view->objectidreadbuffer.map()[0];

		//draw the actual rendered image to imgui
		ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);
		ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, {0.0f, 0.0f});

		ImGui::ImageButton("###1",
			view->display.imguitexture,
			displaysize,
			{ 0.0f, 0.0f }, //bottom left uv
			{ displaysize.x / view->display.framebuffersize.x, displaysize.y / view->display.framebuffersize.y } //top right UV
		);
		ImGui::PopStyleVar(2);

		if (ImGui::BeginPopupContextItem()) // Uses item's ID and right mouse button by default
		{
			ImGui::SeparatorText("Plot settings");
			ImGuiext::Input("View name", &LabCore::getCurrentViewInstance()->name);

			if (ImGui::Checkbox("log x", (bool*)&view->settings.logx)) {
				if (view->settings.logx) {
					view->camera.domain.left = log10f(Base::maxVal(view->camera.domain.left, 0.01f));
					view->camera.domain.right = log10f(Base::maxVal(view->camera.domain.right, 0.01f));

					if (view->camera.domain.left >= view->camera.domain.right) {
						view->camera.domain.right = view->camera.domain.left + 1.0f;
					}
				}
				else {
					view->camera.domain.left = Base::powReal32(10.0f, view->camera.domain.left);
					view->camera.domain.right = Base::powReal32(10.0f, view->camera.domain.right);
				}

				updateXlock(view);
			}

			if(ImGui::Checkbox("log y", (bool*)&view->settings.logy)) {

			}

			ImGuiext::Input("x unit", &view->settings.x_unit);
			ImGuiext::Input("y unit", &view->settings.y_unit);

			view->xlock = LabCore::ImGuiext::viewSelector("xlock", view->xlock, PlotView::getViewTypeName());

			ImGui::EndPopup();
		}


		if(ImGui::Begin("render stats")) {
			ImGui::Text("FPS: %f", 1.0f / Engine::getTimeStep());
			ImGui::Text("Delta Mouse: %f, %f", Engine::Events::getDeltaMousePos().x, Engine::Events::getDeltaMousePos().y);
			ImVec2 wp = ImGui::GetWindowPos();
			ImGui::Text("window pos: %f, %f", wp.x, wp.y);
			//ImGui::Text("%f", (glm::mat2(view->scene) * glm::vec2(1, 0)).x);
			ImGui::Text("hovered entity: %u", view->settings.hovered);
			ImGui::Text("hovered entity: %u", view->settings.selected);
		}
		ImGui::End();

		return true;
	}

	static PH::bool32 instantiateViewWithoutGrid(View* view) {
		view->display = Engine::createImGuiDisplay(2560, 1080);
		LabCore::initScene(&view->scene);

		view->dragging = false;
		view->settings.logx = false;
		view->settings.logy = false;
		view->settings.x_unit = Engine::String::create("");
		view->settings.y_unit = Engine::String::create("");
		view->camera = createPlotCamera(Engine::Box2D::create(-2.0f, 2.0f, 2.0f, -2.0f), { 0.0f, 0.0f });

		view->objectidreadbuffer = Engine::DynamicGPUBuffer<uint32>::create(1, GFX::BUFFER_USAGE_TRANSFER_DST_BIT);

		return true;
	}

	static PH::bool32 instantiateView(View* view) {

		instantiateViewWithoutGrid(view);

		entt::entity ent = LabCore::createEntity(&view->scene);
		LabCore::addComponent<LabCorePLT::Grid2D>(&view->scene, ent, {});

		auto* lib = LabCore::getAssetLibrary();
		lib->addPersistentAsset<Scene>(&view->scene, Engine::createRandomUUID(), "Sceneplot");

		return true;
	}

	static PH::bool32 destroyView(View* data) {
		return true;
	}

	real64 scrollspeed = 0.001;

	//transforms the mouseposition to the viewspace
	static glm::vec2 transFormMousePosToDomain(glm::vec2 mousepos, glm::vec2 viewport, Engine::Box2D domain) {
		glm::vec2 r;
		r.x = domain.left + (mousepos.x / viewport.x) * (domain.right - domain.left);
		r.y = domain.bottom + (mousepos.y / viewport.y) * (domain.top - domain.bottom);

		return r;
	}

	static bool32 forwardEventToEntity(View* view, const PH::Platform::Event& e, entt::entity entity) {
		bool32 handled = false;
		for (auto& desc : Scene::scenecomponentdescriptions) {
			if (desc.onEvent_ && desc.hasComponent_(entity, &view->scene)) {

				//if the component handles the event, it returns true and view on event can return true;
				if (desc.onEvent_(entity, &view->scene, e)) {
					handled = true;
				}
			}
		}

		return handled;
	}

	static PH::bool32 ViewOnEvent(View* view, const PH::Platform::Event& e) {
		LabCore::setCurrentSceneProperties(&view->sceneproperties);

		if (e.type == PH_EVENT_TYPE_MOUSEBUTTON_PRESSED) {
			if (view->scene.registry.valid(view->settings.hovered)) {
				view->settings.selected = view->settings.hovered;

				if (forwardEventToEntity(view, e, view->settings.hovered)) {
					return true;
				}
			}
			if (e.lparam == PH_LMBUTTON) {
				view->dragging = true;
				return true;
			}
		}
		
		if (e.type == PH_EVENT_TYPE_MOUSE_SCROLLED && LabCore::isViewHovered()) {
			bool32 handled = false;
			if (view->scene.registry.valid(view->settings.hovered)) {
				if (forwardEventToEntity(view, e, view->settings.hovered)) {
					return true;
				}
			}

			int16 delta = (int16)(void*)e.lparam;

			real32 zoom = 1.0f - (real32)delta * scrollspeed;

			glm::vec2 mp_ss = LabCore::getViewMousePos();
			glm::vec2 windowsize =LabCore::getViewSize();

			glm::vec2 mp_ws = transFormMousePosToDomain(mp_ss, windowsize, view->camera.domain);

			Engine::Box2D range = view->camera.domain;

			//update mouseevents
			if (PH::Engine::Events::isKeyPressed(PH_CONTROL)) {
				range.right = (range.right - mp_ws.x) * zoom + mp_ws.x;
				range.left = (range.left - mp_ws.x) * zoom + mp_ws.x;
			}
			else {
				range.top = (range.top - mp_ws.y) * zoom + mp_ws.y;
				range.bottom = (range.bottom - mp_ws.y) * zoom + mp_ws.y;
			}

			view->camera.domain = range;

			updateXlock(view);

			/*
			if (xlock) {
				xlock->range.left = range.left;
				xlock->range.right = range.right;
			}
			*/
		}
		
		return true;
	}

	static PH::bool32 deserializeView(View* view, const YAML::Node& node) {

		instantiateViewWithoutGrid(view);

		if (node["scene"]) {
			LabCore::deserializeScene(node["scene"], &view->scene);
		}
		else {
			LabCore::initScene(&view->scene);
		}

		Engine::AssetID sceneid;
		if (node["sceneid"]) {
			sceneid = node["sceneid"].as<Engine::AssetID>();
		}
		else {
			sceneid = Engine::createRandomUUID();
		}

		LabCore::getAssetLibrary()->addPersistentAsset<Scene>(&view->scene, sceneid, getCurrentViewInstance()->name.getC_Str());

		view->xlock = 0;
		view->dragging = false;
		view->settings = {};
		view->camera = {};

		if (node["xlock"]) {
			view->xlock = node["xlock"].as<ViewID>();
		}

		if (node["logx"]) {
			view->settings.logx = node["logx"].as<bool32>();
		}

		if (node["logy"]) {
			view->settings.logy = node["logy"].as<bool32>();
		}

		if (node["xunit"]) {
			view->settings.x_unit = node["xunit"].as<Engine::String>();
		}
		else {
			view->settings.x_unit = Engine::String::create("");
		}

		if (node["yunit"]) {
			view->settings.y_unit = node["yunit"].as<Engine::String>();
		}
		else {
			view->settings.y_unit = Engine::String::create("");
		}

		if (node["camera"]) {
			deserializeCamera(node["camera"], &view->camera);
		}

		return true;
	}

	static PH::bool32 serializeView(View* data, YAML::Emitter& out) {
		out << YAML::BeginMap;
		out << YAML::Key << "scene" << YAML::Value;
		LabCore::serializeScene(out, &data->scene);

		out << YAML::Key << "sceneid" << YAML::Value << data->scene.id;
		out << YAML::Key << "logx" << YAML::Value << data->settings.logx;
		out << YAML::Key << "logy" << YAML::Value << data->settings.logy;
		out << YAML::Key << "xunit" << YAML::Value << data->settings.x_unit.getC_Str();
		out << YAML::Key << "yunit" << YAML::Value << data->settings.y_unit.getC_Str();
		out << YAML::Key << "xlock" << YAML::Value << data->xlock;

		out << YAML::Key << "camera" << YAML::Value;
		serializeCamera(out, data->camera);
		out << YAML::EndMap;

		return true;
	}

	LabCore::ViewDescription createPlotViewDescription() {
		LabCore::ViewDescription d{};
		d.draw_ = (LabCore::ViewDrawFunction)drawView;
		d.onUpdate_ = (LabCore::ViewOnUpdateFunction)updateView;
		d.onEvent_ = (LabCore::ViewOnEventFunction)ViewOnEvent;

		d.destroy_ = (LabCore::ViewDestroyFunction)destroyView;
		d.instantiate_ = (LabCore::ViewInstantiateFunction)instantiateView;

		d.serialize_ = (LabCore::ViewSerializeFunction)serializeView;
		d.deserialize_ = (LabCore::ViewDeserializeFunction)deserializeView;

		d.windowpadding = { 0,0 };
		d.windowflags = 0;

		//d.deserialize_ = (LabCore::ViewDeserializeFunction)deserializeView;
		//d.serialize_ = (LabCore::ViewSerializeFunction)serializeView;

		d.name = Engine::String::create(View::getViewTypeName());
		d.instancedatasize = sizeof(View);

		return d;
	}

	void drawRenderTest(View* view) {

		Engine::BatchRenderer2D* renderer = LabCore::getRenderer2D();

		renderer->drawLine({ 100.0f, 100.0f }, { 500.0f, 100.0f }, 0.5f, 15.0f);
		renderer->drawCircle({ 100.0f, 100.0f, 1.0f }, 0.0f, { 10.0f, 10.0f }, { 1.0f, 0.0f, 1.0f, 1.0f });
		renderer->drawCircle({ 700.0f, 500.0f, 1.0f }, 0.0f, { 100.0f, 100.0f }, { 0.0f, 1.0f, 0.0f, 1.0f });
		renderer->drawRectangle({ 100.0, 200.0, 2.0 }, 0.0, { 100.0f, 100.0f }, { 1.0f, 0.0, 0.0, 1.0 });

		auto* font = LabCore::getAssetLibrary()->getLoadedAssetByReference<Engine::Font>("defaultfont");
		renderer->drawText("Hello world! I want to show you some more text", { 200.0f, 200.0f, 0.0f }, 400.0f, font);
	
	
	}

}