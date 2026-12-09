#pragma once
#include <Platform/platformAPI.h>
#include <Engine/Engine.h>

namespace PH::Engine {

	/// <summary>
	/// retrieves a filename with the use of a file dialog
	/// </summary>
	/// <param name="filter">filter for allowed filenames eg *.png</param>
	/// <returns></returns>
	Engine::String getFileNameFileDialog(const char* filter) {
		char buffer[256];
		
		PH::Platform::OpenFileDialogInfo i{};
		i.filter = filter;
		i.flags = PH_DIALOG_FILEMUSTEXIST;
		i.read = false;
		i.resultbuffer = buffer;
		i.resultbuffersize = 256;
		i.startingdir = nullptr;

		if (PH::Platform::openFileDialog(i)) {
			return Engine::String::create(buffer);
		}

		return Engine::String::create("");
	}

	bool32 getFileNameFileDialog(const char* filter, char* buffer, sizeptr buffersize) {

		PH::Platform::OpenFileDialogInfo i{};
		i.filter = filter;
		i.flags = PH_DIALOG_FILEMUSTEXIST;
		i.read = false;
		i.resultbuffer = buffer;
		i.resultbuffersize = buffersize;
		i.startingdir = nullptr;

		return PH::Platform::openFileDialog(i);
	}

}