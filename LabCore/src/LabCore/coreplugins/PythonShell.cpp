

#include "PythonShell.h"
#include <Engine/Display.h>
#include <LabCore/LabCore.h>
#include <Engine/coreassets/Font.h>

#include <pybind11/pybind11.h>
#include <pybind11/embed.h>
#include <pybind11/numpy.h>
#include <Engine/YamlExtensions.h>
#include <Engine/imgui/extensions.h>

namespace py = pybind11;

namespace PH::LabCore {

	

	struct pythonShellInstance {
		Engine::String buffer;
	};

	bool32 pythonShellInstantiate(pythonShellInstance* shell) {
		shell->buffer = Engine::String::create("");
		return true;
	}

	void pythonShellSerialize(pythonShellInstance* shell, YAML::Emitter& out) {

		out << "no data";
	}

	void pythonShellDeserialize(pythonShellInstance* shell, YAML::Node in) {
		pythonShellInstantiate(shell);
	}

	pythonShellInstance* focussedshell = nullptr;

	bool32 pythonShellUpdate(void* instancedata) {
		return true;
	}



	bool32 pythonShellDraw(pythonShellInstance* shell) {
		
		ImGuiext::Input("command", &shell->buffer); ImGui::SameLine();

		if (ImGui::Button("run")) {
			try {
				py::exec(shell->buffer.getC_Str());
			}
			catch (py::error_already_set& e) {
				Engine::INFO << e.what();
			}


		}

		return true;
	}

	bool32 pythonShellDestroy(void* instancedata) {
		return true;
	}

	void printToConsole(const char* message) {
		
	}

	void removeCharacterAtCursor(pythonShellInstance* shell) {
	
	}

	bool32 pythonShellOnEvent(pythonShellInstance* shell, const PH::Platform::Event& event) {

		return true;
	}
	ViewDescription getPythonShellViewDescription() {
		ViewDescription r{};
		r.deserialize_ = (ViewDeserializeFunction)pythonShellDeserialize;
		r.serialize_ = (ViewSerializeFunction)pythonShellSerialize;

		r.instantiate_ = (ViewInstantiateFunction)pythonShellInstantiate;
		r.draw_ = (ViewDrawFunction)pythonShellDraw;
		r.onUpdate_ = (ViewOnUpdateFunction)pythonShellUpdate;
		r.onEvent_ = (ViewOnEventFunction)pythonShellOnEvent;
		r.name = Engine::String::create("python shell");
		r.instancedatasize = sizeof(pythonShellInstance);



		return r;
	}


	
}