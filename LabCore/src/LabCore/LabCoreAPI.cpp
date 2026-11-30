#include "LabCore.h"
#include "LabCoreAPI.h"
#include <pybind11/pybind11.h>
#include "View.h"

namespace PH::LabCore {

	PH_LABCORE_API void addView(const ViewDescription& view) {
		appcontext->views.pushBack(Engine::Allocator::push<ViewDescription>(view));
	}

	PH_LABCORE_API glm::vec2 getViewSize() {

		Engine::Box2D region = LabCore::openview->region;
		return { region.right - region.left, region.top - region.bottom };
	}

	//returns all instances that match the viewtype
	Engine::ArrayList<ViewInstance*> getAllViewInstancesOfType(const char* viewtypename) {
		return getAllViewInstancesOfType(viewtypename, appcontext->viewinstances.getArray(), appcontext->views.getArray());
	}

	//returns the viewinstance with the id;
	ViewInstance* getViewInstanceWithID(ViewID id) {
		return getViewInstanceWithID(id, appcontext->viewinstances.getArray());
	}

	glm::vec2 getViewMousePos() {
		Engine::Box2D region = LabCore::openview->region;
		glm::vec2 mp = Engine::Events::getMousePos();

		return mp - region.bottomleft;
	}

	Engine::BatchRenderer2D* getRenderer2D() {
		return &appcontext->batchrenderer;
	}

	Engine::Renderer2D::Wrapper* getRenderer2D_depc() {
		return &appcontext->renderer2D;
	}

	PH::Platform::GFX::GraphicsPipeline getDefault2DGraphicsPipeline() {
		return appcontext->defaultgraphicspipeline2D;

	}
	PH::Platform::GFX::GraphicsPipeline getDefault2DFontPipeline() {
		return appcontext->defaultfontpipeline2D;
	}

	bool32 isViewFocussed() {
		return LabCore::openview->isfocussed;
	}

	ViewInstance* getCurrentViewInstance() {
		return LabCore::openview;
	}

	bool32 isViewHovered() {
		return LabCore::openview->ishovered;
	}

	Engine::AssetLibrary* getAssetLibrary() {
		return &LabCore::appcontext->assets;
	}

	Base::SubString getCurrentProjectDir() {
		return appcontext->projectdir.getSubString();
	}

	Base::SubString getHomeDirectory() {
		return appcontext->labcorehome.getSubString();
	}

	void addImportAssetCallback(const char* extension, importAssetCallback callback) {
		appcontext->importcallbacks.add(extension, callback);
	}

	void addOnRenderCallback(onRenderCallback callback) {
		appcontext->onrendercallbacks.pushBack(callback);
	}

	namespace py = pybind11;

	PyObject* createPythonModule(const char* name)
	{
		py::module_ module = py::module_::create_extension_module(
			name, nullptr, new PyModuleDef{}
		);

		PyObject* modules = PyImport_GetModuleDict();

		if (PyDict_SetItemString(modules, name, module.ptr()) < 0)
			throw py::error_already_set();

		return module.release().ptr();
	}
}