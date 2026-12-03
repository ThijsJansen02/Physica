#pragma once
#include <Base/Datastructures/String.h>
#include <Base/Datastructures/Array.h>
#include <Base/Base.h>
#include <Base/Basetypes.h>

#include <imgui.h>

#include "Events.h"
#include "enums.h"

/*
struct ImDrawChannel;               // Temporary storage to output draw commands out of order, used by ImDrawListSplitter and ImDrawList::ChannelsSplit()
struct ImDrawCmd;                   // A single draw command within a parent ImDrawList (generally maps to 1 GPU draw call, unless it is a callback)
struct ImDrawData;                  // All draw command lists required to render the frame + pos/size coordinates to use for the projection matrix.
struct ImDrawList;                  // A single draw command list (generally one per window, conceptually you may see this as a dynamic "mesh" builder)
struct ImDrawListSharedData;        // Data shared among multiple draw lists (typically owned by parent ImGui context, but you may create one yourself)
struct ImDrawListSplitter;          // Helper to split a draw list into different layers which can be drawn into out of order, then flattened back.
struct ImDrawVert;                  // A single vertex (pos + uv + col = 20 bytes by default. Override layout with IMGUI_OVERRIDE_DRAWVERT_STRUCT_LAYOUT)
struct ImFont;                      // Runtime data for a single font within a parent ImFontAtlas
struct ImFontAtlas;                 // Runtime data for multiple fonts, bake multiple fonts into a single texture, TTF/OTF font loader
struct ImFontAtlasBuilder;          // Opaque storage for building a ImFontAtlas
struct ImFontAtlasRect;             // Output of ImFontAtlas::GetCustomRect() when using custom rectangles.
struct ImFontBaked;                 // Baked data for a ImFont at a given size.
struct ImFontConfig;                // Configuration data when adding a font or merging fonts
struct ImFontGlyph;                 // A single font glyph (code point + coordinates within in ImFontAtlas + offset)
struct ImFontGlyphRangesBuilder;    // Helper to build glyph ranges from text/string data
struct ImFontLoader;                // Opaque interface to a font loading backend (stb_truetype, FreeType etc.).
struct ImTextureData;               // Specs and pixel storage for a texture used by Dear ImGui.
struct ImTextureRect;               // Coordinates of a rectangle within a texture.
struct ImColor;                     // Helper functions to create a color that can be converted to either u32 or float4 (*OBSOLETE* please avoid using)

// Forward declarations: ImGui layer
struct ImGuiContext;                // Dear ImGui context (opaque structure, unless including imgui_internal.h)
struct ImGuiIO;                     // Main configuration and I/O between your application and ImGui (also see: ImGuiPlatformIO)
struct ImGuiInputTextCallbackData;  // Shared state of InputText() when using custom ImGuiInputTextCallback (rare/advanced use)
struct ImGuiKeyData;                // Storage for ImGuiIO and IsKeyDown(), IsKeyPressed() etc functions.
struct ImGuiListClipper;            // Helper to manually clip large list of items
struct ImGuiMultiSelectIO;          // Structure to interact with a BeginMultiSelect()/EndMultiSelect() block
struct ImGuiOnceUponAFrame;         // Helper for running a block of code not more than once a frame
struct ImGuiPayload;                // User data payload for drag and drop operations
struct ImGuiPlatformIO;             // Interface between platform/renderer backends and ImGui (e.g. Clipboard, IME, Multi-Viewport support). Extends ImGuiIO.
struct ImGuiPlatformImeData;        // Platform IME data for io.PlatformSetImeDataFn() function.
struct ImGuiPlatformMonitor;        // Multi-viewport support: user-provided bounds for each connected monitor/display. Used when positioning popups and tooltips to avoid them straddling monitors
struct ImGuiSelectionBasicStorage;  // Optional helper to store multi-selection state + apply multi-selection requests.
struct ImGuiSelectionExternalStorage;//Optional helper to apply multi-selection requests to existing randomly accessible storage.
struct ImGuiSelectionRequest;       // A selection request (stored in ImGuiMultiSelectIO)
struct ImGuiSizeCallbackData;       // Callback data when using SetNextWindowSizeConstraints() (rare/advanced use)
struct ImGuiStorage;                // Helper for key->value storage (container sorted by key)
struct ImGuiStoragePair;            // Helper for key->value storage (pair)
struct ImGuiStyle;                  // Runtime data for styling/colors
struct ImGuiTableSortSpecs;         // Sorting specifications for a table (often handling sort specs for a single column, occasionally more)
struct ImGuiTableColumnSortSpecs;   // Sorting specification for one column of a table
struct ImGuiTextBuffer;             // Helper to hold and append into a text buffer (~string builder)
struct ImGuiTextFilter;             // Helper to parse and apply text filters (e.g. "aaaaa[,bbbbb][,ccccc]")
struct ImGuiViewport;               // A Platform Window (always 1 unless multi-viewport are enabled. One per platform window to output to). In the future may represent Platform Monitor
struct ImGuiWindowClass;            // Window class (rare/advanced uses: provide hints to the platform backend via altered viewport flags and parent/child info)

typedef unsigned long long ImU64;	// 64-bit unsigned integer

#ifndef ImTextureID
typedef ImU64 ImTextureID;      // Default: store up to 64-bits (any pointer or integer). A majority of backends are ok with that.
#endif

*/

//should be removed in the future once threads are moved to the platform side
#include <Windows.h>

//used for a function that must be imported via a dll
#define PH_DLL_IMPORT 

//used for a function that must be exported
#define PH_DLL_EXPORT extern "C" __declspec(dllexport)

//platform export functions
//
//
///////////////////////////
#define PH_CONSOLE_WRITE(name) void name(const PH::Base::SubString& str)
#define PH_LOAD_FILE(name) PH::bool32 name(PH::Platform::FileBuffer* file, const char* filepath)
#define PH_UNLOAD_FILE(name) PH::bool32 name(PH::Platform::FileBuffer* file)
#define PH_WRITE_FILE(name) PH::bool32 name(const PH::Platform::FileBuffer& file, const char* filepath)

#define PH_GET_TIME_MS(name) PH::real64 name()
#define PH_CREATE_THREAD(name) PH::bool32 name(const PH::Platform::ThreadCreateInfo& info, PH::Platform::Thread* thread)

#define PH_OPEN_FILE_DIALOG(name) PH::bool32 name(const PH::Platform::OpenFileDialogInfo& info)
#define PH_LIST_DIRECTORIES(name) PH::sizeptr name(char* buffer, PH::sizeptr buffersize, const char* filepath)

//platform import definitions
//
//
//
///////////////////////////
#define PH_APPLICATION_UPDATE(name) bool name(PH::Platform::Context context)
#define PH_APPLICATION_INITIALIZE(name) bool name(PH::Platform::Context context)
#define PH_APPLICATION_DESTROY(name) bool name(PH::Platform::Context context)


namespace PH::Platform {

	typedef int32(ThreadProc)(void* userdata);

	struct ThreadCreateInfo {
		ThreadProc* threadproc;
		bool32 usegfx;
		void* userdata;

		sizeptr threadworkmemorysize = KILO_BYTE;
	};

	struct Thread {
		uint32 id;
		HANDLE handle;
	};

#define PH_DIALOG_READONLY                 0x00000001
#define PH_DIALOG_OVERWRITEPROMPT          0x00000002
#define PH_DIALOG_HIDEREADONLY             0x00000004
#define PH_DIALOG_NOCHANGEDIR              0x00000008
#define PH_DIALOG_SHOWHELP                 0x00000010
#define PH_DIALOG_ENABLEHOOK               0x00000020
#define PH_DIALOG_ENABLETEMPLATE           0x00000040
#define PH_DIALOG_ENABLETEMPLATEHANDLE     0x00000080
#define PH_DIALOG_NOVALIDATE               0x00000100
#define PH_DIALOG_ALLOWMULTISELECT         0x00000200
#define PH_DIALOG_EXTENSIONDIFFERENT       0x00000400
#define PH_DIALOG_PATHMUSTEXIST            0x00000800
#define PH_DIALOG_FILEMUSTEXIST            0x00001000
#define PH_DIALOG_CREATEPROMPT             0x00002000
#define PH_DIALOG_SHAREAWARE               0x00004000
#define PH_DIALOG_NOREADONLYRETURN         0x00008000
#define PH_DIALOG_NOTESTFILECREATE         0x00010000
#define PH_DIALOG_NONETWORKBUTTON          0x00020000

	struct OpenFileDialogInfo {
		PH::sizeptr resultbuffersize;
		char* resultbuffer;
		
		const char* filter;

		//if left nullptr the filedir will start in the currentdirectory
		const char* startingdir;
		PH::bool32 read;
		uint32 flags;
	};

	struct Context {
		Base::Array<PH::Platform::Event> events;

		uint32 windowwidth;
		uint32 windowheight;

		PH::sizeptr appmemsize;
		void* appmemory;

		//why does the imgui context need to be stored here? well, the imgui context needs to be created on the same thread as the rendering context, which is the main thread. but the application entry point is called from a different thread, so we need to store the imgui context here so that it can be accessed from the application entry point.
		ImGuiContext* imguicontext;

		//the ellapsed time of the program since startup in seconds
		real64 ellapsedtimeseconds;

	};

	struct FileBuffer {
		void* data;
		PH::sizeptr size;
	};

	namespace GFX {
		typedef uint64 id;
		typedef id RenderpassDescription;
		typedef id GraphicsPipeline;
		typedef id Shader;
		typedef id Framebuffer;
		typedef id Buffer;
		typedef id DescriptorSetLayout;
		typedef id DescriptorSet;
		typedef id Texture;


		/// <summary>
		/// describes the binding of a vertexbuffer, the binding specifies for which vertexbinding we want to give a description. 
		/// Stride is the per vertex/instance size. 
		/// inputrate describes if the pipeline should read the data per vertex or per instance.
		/// </summary>
		struct VertexInputBindingDescription {

			PH::uint32 binding;
			PH::uint32 stride;
			VertexInputRate inputrate;
		};

		/// <summary>
		/// describes the input attributes for a binding.
		/// 
		/// location is the location within the binding.
		/// format is the format that is used in the.
		/// </summary>
		struct VertexInputAttributeDescription {

			PH::uint32 binding;
			PH::uint32 location;
			GFX::Format format;
			PH::uint32 offset;
		};

		struct AttachmentReference {

			//the index of the attachment that is referenced
			uint32 attachmentindex;

			//the layout that the image should have when this subpass is performed
			ImageLayout layout;
		};

		//renderpasses can have multiple subpasses, a subpass is a single pass that is performed on the attachments. a subpass can have multiple color attachments and a depth attachment. a subpass can also have input attachments, which are attachments that are read from but not written to.
		struct SubPass {
			Base::Array<AttachmentReference> colorattachments;
			AttachmentReference* depthstencilattachment;
			PipelineBindPoint bindpoint;
		};

		//a subpass dependency describes the dependency between two subpasses. it describes the source and destination subpass, as well as the stage and access masks for both subpasses.
		//the source subpass is the subpass that is executed before the destination subpass. the destination subpass is the subpass that is executed after the source subpass.
		struct SubpassDependency {
			uint32 srcsubpass;
			uint32 dstsubpass;

			PipelineStageFlags srcstagemask;
			AccessFlags srcaccessmask;

			PipelineStageFlags dststagemask;
			AccessFlags dstaccessmask;
		};

		struct AttachmentDescription {
			ImageLayout initiallayout;
			ImageLayout finallayout;

			Format format;
			AttachmentLoadOp loadop;
			AttachmentStoreOp storeop;
		};

		struct RenderpassDescriptionCreateinfo {
			PH::Base::Array<AttachmentDescription> attachments;
			PH::Base::Array<SubPass> subpasses;
			PH::Base::Array<SubpassDependency> dependencies;
		};

		struct FramebufferCreateInfo {

			PH::Base::Array<Texture> attachments;

			uint32 height;
			uint32 width;

			RenderpassDescription renderpassdescription;
		};

		enum struct ShaderSourceType {
			VULKAN_GLSL,
			VULKAN_BINARIES
		};

		struct ShaderCreateinfo {
			void* sourcecode;
			sizeptr size;
			ShaderStageFlags stage;

			//the type of the source code
			ShaderSourceType sourcetype;

			//set to a directory if you want to save a binary in a location
			const char* chachedir;
		};

		struct PushConstantRange {
			ShaderStageFlags shaderstages;
			sizeptr offset;
			sizeptr size;
		};

		struct BlendState {
			bool32 blend;
		};

		struct GraphicsPipelineCreateinfo {

			PH::Base::Array<Shader> shaderstages;
			PH::Base::Array<DescriptorSetLayout> layouts;

			PrimitiveTopology topology;
			RenderpassDescription renderpass;

			PH::bool32 blendenable;
			PH::Base::Array<BlendState> blendstates;

			//bool32 blend;
			///uint32 colorblendattachments;

			CullModeFlags cullmode;
			bool32 depthtest;

			PH::Base::Array<PushConstantRange> pushconstantranges;

			PH::Base::Array<VertexInputBindingDescription> vertexbindingdescriptions;
			PH::Base::Array<VertexInputAttributeDescription> vertexattributedescriptions;
		};

		struct uivec2 {
			union {
				struct {
					uint32 x;
					uint32 y;
				};

				struct {
					uint32 width;
					uint32 height;
				};
			};
		};

		union ClearColorValue {
			float       float32[4];
			int32_t     int32[4];
			uint32_t    uint32[4];
		};

		struct ClearDepthStencilValue {
			float       depth;
			uint32_t    stencil;
		};

		union ClearValue {
			ClearColorValue           color;
			ClearDepthStencilValue    depthStencil;
		};

		struct RenderpassbeginInfo {
			RenderpassDescription description;
			Framebuffer framebuffer;

			PH::Base::Array<ClearValue> clearvalues;

			uivec2 renderarea;
		};

		struct DescriptorSetCreateinfo {
			bool32 dynamic;
			DescriptorSetLayout layout;
		};

		struct DescriptorBufferInfo {
			Buffer buffer;
			sizeptr offset;
			sizeptr range;
		};

		struct DescriptorImageInfo {
			Texture texture;
		};

		struct DescriptorWrite {
			DescriptorSet dstset;
			uint32 dstbinding;
			uint32 arrayelement;
			uint32 descriptorcount;

			//if dynamicwrite is set the write only applies to the current frame, the descriptor sets bound to the frames in flight are not written
			bool32 dynamicwrite;

			void* descriptorinfo;

			DescriptorType type;
		};

		struct Viewport {
			real32 x;
			real32 y;
			real32 width;
			real32 height;
		};

		struct Scissor {
			uint32 x;
			uint32 y;
			uint32 width; 
			uint32 height;
		};

		struct BufferCreateinfo {
			sizeptr size;
			void* data;
			BufferUsageFlags bufferusage;
			MemoryPropertyFlags memoryproperties;
			bool32 dynamic;
		};

		struct DescriptorBinding {
			PH::uint32 binding;
			PH::Platform::GFX::DescriptorType type;
			PH::uint32 descriptorcount;
			PH::Platform::GFX::ShaderStageFlags shaderstages;
			bool32 updateafterbind;
		};

		struct DescriptorSetLayoutCreateinfo {
			Base::Array<DescriptorBinding> bindings;
		};

		struct TextureCreateInfo {
			uint32 width;
			uint32 height;

			uint32 ArrayLayers = 1;
			ImageViewType viewtype = ImageViewType::IMAGE_VIEW_TYPE_2D;

			void* data;
			PH::Platform::GFX::ImageUsageFlags usage;
			PH::Platform::GFX::Format format;
		};

		struct Extent {
			uint32 width, height, depth;
		};

		struct Offset {
			int32 x, y, z;
		};
	}

#define PH_GFX_NULL 0

//platform gfx definitions
#define PH_GFX_DRAW(name) PH::bool32 name(PH::uint32 vertexcount, PH::uint32 instancecount, PH::uint32 firstvertex, PH::uint32 firstinstance)
#define PH_GFX_DRAW_INDEXED(name) PH::bool32 name(PH::uint32 indexcount, PH::uint32 instancecount, PH::uint32 firstindex, PH::uint32 firstinstance)

#define PH_GFX_SET_VIEWPORTS(name) PH::bool32 name(PH::Platform::GFX::Viewport* viewports, PH::uint32 count)
#define PH_GFX_SET_SCISSORS(name) PH::bool32 name(PH::Platform::GFX::Scissor* scissors, PH::uint32 count)

#define PH_GFX_CREATE_BUFFERS(name) PH::bool32 name(PH::Platform::GFX::BufferCreateinfo* createinfos, PH::Platform::GFX::Buffer* buffers, PH::uint32 count)
#define PH_GFX_DESTROY_BUFFERS(name) PH::bool32 name(PH::Platform::GFX::Buffer* buffers, PH::uint32 count)
#define PH_GFX_BIND_INDEXBUFFER(name) PH::bool32 name(PH::Platform::GFX::Buffer buffer, PH::sizeptr offset)
#define PH_GFX_BIND_VERTEXBUFFERS(name) PH::bool32 name(PH::uint32 firstbinding, PH::uint32 nbindings, PH::Platform::GFX::Buffer* buffers, PH::sizeptr* offsets)
#define PH_GFX_COPY_BUFFER(name) PH::bool32 name(PH::Platform::GFX::Buffer srcbuffer, PH::Platform::GFX::Buffer dstbuffer, PH::sizeptr size, PH::sizeptr srcoffset, PH::sizeptr dstoffset)
#define PH_GFX_MAP_BUFFER(name) PH::bool32 name(void** memory, PH::Platform::GFX::Buffer buffer)
#define PH_GFX_UNMAP_BUFFER(name) PH::bool32 name(PH::Platform::GFX::Buffer buffer)

#define PH_GFX_CREATE_DESCRIPTOR_SET_LAYOUT(name) PH::bool32 name(PH::Platform::GFX::DescriptorSetLayoutCreateinfo* createinfos, PH::Platform::GFX::DescriptorSetLayout* layouts, uint32 count)
#define PH_GFX_CREATE_DESCRIPTOR_SETS(name) PH::bool32 name(PH::Platform::GFX::DescriptorSetCreateinfo* createinfos, PH::Platform::GFX::DescriptorSet* descriptorsets, PH::uint32 count)
#define PH_GFX_DESTROY_DESCIPTOR_SET_LAYOUTS(name) PH::bool32 name(PH::Platform::GFX::DescriptorSetLayout* layouts, PH::uint32 count)
#define PH_GFX_DESTROY_DESCRIPTOR_SETS(name) PH::bool32 name(PH::Platform::GFX::DescriptorSet* descriptorsets, PH::uint32 count)
#define PH_GFX_UPDATE_DESCRIPTOR_SETS(name) PH::bool32 name(PH::Platform::GFX::DescriptorWrite* writes, PH::uint32 count)
#define PH_GFX_BIND_DESCRIPTOR_SETS(name) PH::bool32 name(PH::Platform::GFX::DescriptorSet* sets, PH::uint32 firstset, PH::uint32 count)

#define PH_GFX_BEGIN_RENDERPASS(name) PH::bool32 name(PH::Platform::GFX::RenderpassbeginInfo* renderpassbegininfo)
#define PH_GFX_END_RENDERPASS(name) PH::bool32 name()
#define PH_GFX_CREATE_RENDERPASS_DESCRIPTIONS(name) PH::bool32 name(PH::Platform::GFX::RenderpassDescriptionCreateinfo* createinfos, PH::Platform::GFX::RenderpassDescription* descriptions, PH::uint32 count)

#define PH_GFX_CREATE_FRAMEBUFFERS(name) PH::bool32 name(PH::Platform::GFX::FramebufferCreateInfo* createinfos, PH::Platform::GFX::Framebuffer* framebuffers, PH::uint32 count)

#define PH_GFX_CREATE_TEXTURES(name) PH::bool32 name(PH::Platform::GFX::TextureCreateInfo* createinfos, PH::Platform::GFX::Texture* textures, PH::uint32 count)
#define PH_GFX_DESTROY_TEXTURES(name) PH::bool32 name(PH::Platform::GFX::Texture* textures, PH::uint32 count)


#define PH_GFX_CREATE_SHADERS(name) PH::bool32 name(PH::Platform::GFX::ShaderCreateinfo* createinfos, PH::Platform::GFX::Shader* shaders, PH::uint32 count)
#define PH_GFX_DESTROY_SHADERS(name) PH::bool32 name(PH::Platform::GFX::Shader* shaders, PH::uint32 count)
#define PH_GFX_CREATE_GRAPHICS_PIPELINES(name) PH::bool32 name(PH::Platform::GFX::GraphicsPipelineCreateinfo* createinfos, PH::Platform::GFX::GraphicsPipeline* graphicspipelines, PH::uint32 count)
#define PH_GFX_BIND_GRAPHICS_PIPELINE(name) PH::bool32 name(PH::Platform::GFX::GraphicsPipeline pipeline)


#define PH_GFX_CREATE_IMGUI_IMAGE(name) ImTextureID name(PH::Platform::GFX::Texture texture)
#define PH_GFX_DRAW_IMGUI_WIDGETS(name) PH::bool32 name(ImDrawData* drawdata)

#if defined GFX_IMPORT
#define PLATFORM_GFX_API extern "c" __declspec(dllexport)
#elif defined GFX_EXPORT
#define PLATFORM_GFX_API extern "c" __declspec(dllimport)
#else 
#define PLATFORM_GFX_API
#endif




	/// <summary>
	/// all types that need not be visible to the user of the API
	/// </summary>
	namespace Intern {

		typedef PH_CONSOLE_WRITE(ConsoleWriteFN);
		typedef PH_LOAD_FILE(LoadFileFN);
		typedef PH_UNLOAD_FILE(UnloadFileFN);
		typedef PH_WRITE_FILE(WriteFileFN);

		typedef PH_OPEN_FILE_DIALOG(OpenFileDialogFN);
		typedef PH_LIST_DIRECTORIES(ListFilesFN);

		typedef PH_GET_TIME_MS(getTimeMsFN);

		typedef PH_CREATE_THREAD(createThreadFN);

		//gfx function typedefs
		typedef PH_GFX_DRAW(gfx_DrawFN);
		typedef PH_GFX_DRAW_INDEXED(gfx_DrawIndexedFN);
		typedef PH_GFX_SET_VIEWPORTS(gfx_SetViewportsFN);
		typedef PH_GFX_SET_SCISSORS(GFX_SetScissorsFN);

		typedef PH_GFX_CREATE_BUFFERS(gfx_CreateBuffersFN);
		typedef PH_GFX_DESTROY_BUFFERS(gfx_DestroyBuffersFN);
		typedef PH_GFX_BIND_VERTEXBUFFERS(gfx_BindVertexBuffersFN);
		typedef PH_GFX_BIND_INDEXBUFFER(gfx_BindIndexBufferFN);
		typedef PH_GFX_COPY_BUFFER(gfx_CopyBufferFN);
		typedef PH_GFX_MAP_BUFFER(gfx_MapBufferFN);
		typedef PH_GFX_UNMAP_BUFFER(gfx_UnmapBufferFN);

		typedef PH_GFX_CREATE_DESCRIPTOR_SET_LAYOUT(gfx_CreateDescriptorSetLayoutsFN);
		typedef PH_GFX_CREATE_DESCRIPTOR_SETS(gfx_createDescriptorSetsFN);
		typedef PH_GFX_DESTROY_DESCIPTOR_SET_LAYOUTS(gfx_destroyDesctiptorSetLayoutsFN);
		typedef PH_GFX_DESTROY_DESCRIPTOR_SETS(gfx_DestroyDescriptorSetsFN);
		typedef PH_GFX_UPDATE_DESCRIPTOR_SETS(gfx_updateDescriptorSetsFN);
		typedef PH_GFX_BIND_DESCRIPTOR_SETS(gfx_bindDescriptorSetsFN);

		typedef PH_GFX_CREATE_SHADERS(gfx_CreateShadersFN);
		typedef PH_GFX_DESTROY_SHADERS(gfx_DestroyShadersFN);
		typedef PH_GFX_CREATE_GRAPHICS_PIPELINES(gfx_CreateGraphicsPipelinesFN);
		typedef PH_GFX_BIND_GRAPHICS_PIPELINE(gfx_BindGraphicsPipelineFN);

		typedef PH_GFX_CREATE_TEXTURES(gfx_CreateTexturesFN);
		typedef PH_GFX_DESTROY_TEXTURES(gfx_DestroyTexturesFN);

		typedef PH_GFX_CREATE_RENDERPASS_DESCRIPTIONS(gfx_CreateRenderpassDescriptionFN);
		typedef PH_GFX_CREATE_FRAMEBUFFERS(gfx_CreateFramebuffersFN);

		typedef PH_GFX_BEGIN_RENDERPASS(gfx_BeginRenderpassFN);
		typedef PH_GFX_END_RENDERPASS(gfx_EndRenderpassFN);

		
		typedef PH_GFX_DRAW_IMGUI_WIDGETS(gfx_DrawImguiWidgetsFN);
		typedef PH_GFX_CREATE_IMGUI_IMAGE(gfx_CreateImguiImageFN);

		struct PlatformAPI {

			PH::Platform::Intern::ConsoleWriteFN* consolewrite;
			PH::Platform::Intern::LoadFileFN* loadfile;
			PH::Platform::Intern::UnloadFileFN* unloadfile;
			PH::Platform::Intern::WriteFileFN* writefile;

			PH::Platform::Intern::getTimeMsFN* gettimems;

			PH::Platform::Intern::OpenFileDialogFN* openfiledialog;
			PH::Platform::Intern::ListFilesFN* listfiles;

			PH::Platform::Intern::createThreadFN* createThread;
			
			//gfx functions
			PH::Platform::Intern::gfx_DrawFN* gfxdraw;
			PH::Platform::Intern::gfx_DrawIndexedFN* gfxdrawindexed;
			PH::Platform::Intern::gfx_SetViewportsFN* gfxsetviewports;
			PH::Platform::Intern::GFX_SetScissorsFN* gfxsetscissors;

			PH::Platform::Intern::gfx_CreateBuffersFN* gfxcreatebuffers;
			PH::Platform::Intern::gfx_DestroyBuffersFN* gfxdestroybuffers;
			PH::Platform::Intern::gfx_BindVertexBuffersFN* gfxbindvertexbuffers;			
			PH::Platform::Intern::gfx_BindIndexBufferFN* gfxbindindexbuffer;
			PH::Platform::Intern::gfx_CopyBufferFN* gfxcopybuffers;
			PH::Platform::Intern::gfx_MapBufferFN* gfxmapbuffer;
			PH::Platform::Intern::gfx_UnmapBufferFN* gfxunmapbuffer;

			PH::Platform::Intern::gfx_CreateDescriptorSetLayoutsFN* gfxcreatedescriptorsetlayouts;
			PH::Platform::Intern::gfx_destroyDesctiptorSetLayoutsFN* gfxdestroydescriptorsetlayouts;
			PH::Platform::Intern::gfx_createDescriptorSetsFN* gfxcreatedescriptorsets;
			PH::Platform::Intern::gfx_DestroyDescriptorSetsFN* gfxdestroydescriptorsets;
			PH::Platform::Intern::gfx_updateDescriptorSetsFN* gfxupdatedescriptorsets;
			PH::Platform::Intern::gfx_bindDescriptorSetsFN* gfxbinddescriptorsets;

			PH::Platform::Intern::gfx_CreateRenderpassDescriptionFN* gfxcreaterenderpassdescription;
			PH::Platform::Intern::gfx_CreateFramebuffersFN* gfxcreateframebuffers;

			PH::Platform::Intern::gfx_BeginRenderpassFN* gfxbeginrenderpass;
			PH::Platform::Intern::gfx_EndRenderpassFN* gfxendrenderpass;

			PH::Platform::Intern::gfx_CreateTexturesFN* gfxcreatetextures;
			PH::Platform::Intern::gfx_DestroyTexturesFN* gfxdestroytextures;

			PH::Platform::Intern::gfx_CreateShadersFN* gfxcreateshaders;
			PH::Platform::Intern::gfx_DestroyShadersFN* gfxdestroyshaders;
			PH::Platform::Intern::gfx_CreateGraphicsPipelinesFN* gfxcreategraphicspipelines;
			PH::Platform::Intern::gfx_BindGraphicsPipelineFN* gfxbindgraphicspipeline;

			PH::Platform::Intern::gfx_DrawImguiWidgetsFN* gfxdrawimguiwidgets;
			PH::Platform::Intern::gfx_CreateImguiImageFN* gfxcreateimguiimage;
		};
	}

#ifdef PH_PLATFORM_EXPORT
#define PH_PLATFORM_API __declspec(dllexport)
#else 
#ifdef PH_PLATFORM_IMPORT
#define PH_PLATFORM_API __declspec(dllimport)
#else
#define PH_PLATFORM_API
#endif
#endif

	namespace GFX {
		extern PH_PLATFORM_API Intern::gfx_DrawIndexedFN*	drawIndexed;
		extern PH_PLATFORM_API Intern::gfx_SetViewportsFN*  setViewports;
		extern PH_PLATFORM_API Intern::GFX_SetScissorsFN*   setScissors;
		extern PH_PLATFORM_API Intern::gfx_DrawFN*			draw;
			   
		extern PH_PLATFORM_API Intern::gfx_CreateBuffersFN* createBuffers;
		extern PH_PLATFORM_API Intern::gfx_DestroyBuffersFN* destroyBuffers;
		extern PH_PLATFORM_API Intern::gfx_BindVertexBuffersFN* bindVertexBuffers;
		extern PH_PLATFORM_API Intern::gfx_BindIndexBufferFN* bindIndexBuffer;
		extern PH_PLATFORM_API Intern::gfx_CopyBufferFN* copyBuffer;
		extern PH_PLATFORM_API Intern::gfx_MapBufferFN* mapBuffer;
		extern PH_PLATFORM_API Intern::gfx_UnmapBufferFN* unmapBuffer;
			   
		extern PH_PLATFORM_API Intern::gfx_CreateRenderpassDescriptionFN* createRenderpassDescriptions;
		
		//copies the buffer asynchronous in the commandbuffer of the the current frame
		PH_PLATFORM_API bool32 copyBufferAsynchronous(PH::Platform::GFX::Buffer srcbuffer, PH::Platform::GFX::Buffer dstbuffer, sizeptr size, sizeptr srcoffset, sizeptr dstoffset);
		
		struct ImageToBufferCopyInfo {
			GFX::Texture src;
			GFX::Buffer dst;

			sizeptr bufferoffset;
			GFX::Offset imageoffset;
			GFX::Extent imageextent;
		};

		PH_PLATFORM_API bool32 copyImageToBufferAsynchronous(const ImageToBufferCopyInfo& info);

		struct ImageToImageBlitInfo {
			GFX::Offset srcoffset;
			GFX::Extent srcextent;

			GFX::Offset dstoffset;
			GFX::Extent dstextent;

			GFX::Texture src;
			GFX::Texture dst;
		};

		PH_PLATFORM_API bool32 blitImageToImage(const ImageToImageBlitInfo& info);

		PH_PLATFORM_API bool32 destroyRenderpassDescriptions(GFX::RenderpassDescription* descriptions, uint32 count);
		PH_PLATFORM_API bool32 destroyFrameBuffers(GFX::Framebuffer* framebuffers, uint32 count);

		PH_PLATFORM_API bool32 pushConstants(Platform::GFX::GraphicsPipeline pipe, sizeptr offset, sizeptr size, void* constant, Platform::GFX::ShaderStageFlags shaderstages);
		
		extern PH_PLATFORM_API Intern::gfx_CreateFramebuffersFN* createFramebuffers;
			   
		extern PH_PLATFORM_API Intern::gfx_BeginRenderpassFN* beginRenderpass;
		extern PH_PLATFORM_API Intern::gfx_EndRenderpassFN* endRenderpass;
			   
		extern PH_PLATFORM_API Intern::gfx_CreateDescriptorSetLayoutsFN* createDescriptorSetLayouts;
		extern PH_PLATFORM_API Intern::gfx_destroyDesctiptorSetLayoutsFN* destroyDescriptorSetLayouts;
		extern PH_PLATFORM_API Intern::gfx_createDescriptorSetsFN* createDescriptorSets;
		extern PH_PLATFORM_API Intern::gfx_DestroyDescriptorSetsFN* destroyDescriptorSets;
		extern PH_PLATFORM_API Intern::gfx_updateDescriptorSetsFN* updateDescriptorSets;
		extern PH_PLATFORM_API Intern::gfx_bindDescriptorSetsFN* bindDescriptorSets;
			   
		extern PH_PLATFORM_API Intern::gfx_CreateShadersFN* createShaders;
		extern PH_PLATFORM_API Intern::gfx_DestroyShadersFN* destroyShaders;
		extern PH_PLATFORM_API Intern::gfx_BindGraphicsPipelineFN* bindGraphicsPipeline;
		extern PH_PLATFORM_API Intern::gfx_CreateGraphicsPipelinesFN* createGraphicsPipelines;
				


		extern PH_PLATFORM_API Intern::gfx_CreateTexturesFN* createTextures;
		extern PH_PLATFORM_API Intern::gfx_DestroyTexturesFN* destroyTextures;
			   
		extern PH_PLATFORM_API Intern::gfx_DrawImguiWidgetsFN* drawImguiWidgets;
		extern PH_PLATFORM_API Intern::gfx_CreateImguiImageFN* createImGuiImage;

	}

	PH_PLATFORM_API void getCurrentDirectory(char* buffer, sizeptr maxsize);
	PH_PLATFORM_API bool32 setCurrentDirectory(PH::Base::SubString directory);
	PH_PLATFORM_API bool32 createDirectory(PH::Base::SubString directory);

	PH_PLATFORM_API bool32 setWindowTitle(PH::Base::SubString title);


	extern PH_PLATFORM_API Intern::LoadFileFN* loadFile;
	extern PH_PLATFORM_API Intern::UnloadFileFN* unloadFile;
	extern PH_PLATFORM_API Intern::ConsoleWriteFN* consoleWrite;
	extern PH_PLATFORM_API Intern::WriteFileFN* writeFile;

	extern PH_PLATFORM_API Intern::getTimeMsFN* getTimeMs;

	extern PH_PLATFORM_API Intern::createThreadFN* createThread;
	extern PH_PLATFORM_API Intern::ListFilesFN* listFiles;

	extern PH_PLATFORM_API Intern::OpenFileDialogFN*  openFileDialog;
}