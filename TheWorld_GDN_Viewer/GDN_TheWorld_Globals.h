#pragma once

#pragma warning(push, 0)
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/ref.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/viewport.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/classes/time.hpp>
#pragma warning(pop)

#include "assert.h"
#include "vector"

#include <plog/Log.h>
#include "GDN_TheWorld_Exception.h"
#include "ClientServer.h"
//#include "QuadTree.h"
//#include <MapManager.h>
#include "Viewer_Utils.h"
#include "Utils.h"

//constexpr auto THEWORLD_SEA_LEVEL =												0;

constexpr auto THEWORLD_VIEWER_CHUNK_SIZE_SHIFT =								3;		// 4	// 5;
constexpr auto THEWORLD_VIEWER_HEIGHTMAP_RESOLUTION_SHIFT =						11;		/* 11 */	/* 10 */	// exponent of 2
constexpr auto MIN_RESOLUTION_SHIFT_FOR_TEXTURE_OPTIMIZATIONS =					5;		// exponent of 2

constexpr auto THEWORLD_EVERY_LAYER =											4294967295U;
constexpr auto THEWORLD_TERRAIN_COLLISION_LAYER =								1;
constexpr auto THEWORLD_PLAYER_COLLISION_LAYER =								2;
constexpr auto THEWORLD_OBJECTS_COLLISION_LAYER =								3;

constexpr auto THEWORLD_DEFAULT_STREAM_WORLD =									true;
constexpr auto THEWORLD_DEFAULT_DEPTH_QUAD_ON_PERIMETER_IN_EDITOR =				1;
constexpr auto THEWORLD_DEFAULT_CACHE_QUAD_ON_PERIMETER_IN_EDITOR =				1;
constexpr auto THEWORLD_DEFAULT_DEPTH_QUAD_ON_PERIMETER =						6;	// 3
constexpr auto THEWORLD_DEFAULT_CACHE_QUAD_ON_PERIMETER =						2;	// 1
//constexpr auto THEWORLD_DEFAULT_CACHE_TERRAIN_IMAGES =						true;
//constexpr auto THEWORLD_DEFAULT_CACHE_TERRAIN_TEXTURES_ASYNC =				true;
//constexpr auto THEWORLD_DEFAULT_CACHE_HEIGHTS_FOR_INVISIBLE_QUADRANTS =		true;
//constexpr auto THEWORLD_DEFAULT_CACHE_HEIGHTS_FOR_LOWRES_QUADRANTS =			false;
constexpr auto THEWORLD_DEFAULT_THRESHOLD_CACHE_HEIGHTS =						20000.0f;	// 0.0f	// 20000.0F	// 15000.0F
constexpr auto THEWORLD_DEFAULT_FORCE_HIRES_COLLISION_INFO =					false;
constexpr auto THEWORLD_DEFAULT_DISABLE_TERRAIN_COLLISIONS =					false;
constexpr auto THEWORLD_DEFAULT_THRESHOLD_FOR_GLOBALMAP =						0.0f;	// 200000.0f;
constexpr auto THEWORLD_DEFAULT_REFRESH_QUADRANTS_FACTOR =						1.0f;
constexpr auto THEWORLD_DEFAULT_REFRESH_CHUNKS_FACTOR =							1.0f;	// 0.1f
constexpr auto THEWORLD_DEFAULT_THRESHOLD_FOR_MAP_TEXTURE_OPTIMIZATION =		5000.0f;
constexpr auto THEWORLD_DEFAULT_TEXTURE_OPTIMIZATION_INCREMENT_FACTOR =			4;
constexpr auto THEWORLD_DEFAULT_TEXTURE_OPTIMIZATION_RESOLUTION_INCREMENT =		2;
constexpr auto THEWORLD_DEFAULT_ORIGIN_SHIFT_FACTOR =							2;
constexpr auto THEWORLD_DEFAULT_SHOW_SEA =										true;
constexpr auto THEWORLD_DEFAULT_SHOW_TERRAIN =									true;
constexpr auto THEWORLD_DEFAULT_SHOW_FOG =										true;
constexpr auto THEWORLD_DEFAULT_SHOW_CHUNKS =									false;
constexpr auto THEWORLD_DEFAULT_SHOW_WIREFRAME =								false;
constexpr auto THEWORLD_DEFAULT_FOG_DISTANCE_FACTOR =							1.0f;
//constexpr auto THEWORLD_DEFAULT_DEPTH_QUAD_WITH_COLLISION_INFO =				0;

constexpr auto PLOG_INFO_LEVEL = plog::Severity::info;
constexpr auto PLOG_DEBUG_LEVEL = plog::Severity::debug;
constexpr auto PLOG_VERBOSE_LEVEL = plog::Severity::verbose;
constexpr auto PLOG_DEFAULT_LEVEL = PLOG_DEBUG_LEVEL;
constexpr auto DEFAULT_DEBUG_ENABLED = true;

constexpr auto VISUAL_SERVER_WIREFRAME_MODE = true;

constexpr auto THEWORLD_MAIN_NODE_NAME =						"GDN_TW_Main";
constexpr auto THEWORLD_GLOBALS_NODE_NAME =						"GDN_TW_Globals";
constexpr auto THEWORLD_WORLD_VIEWER_NODE_NAME =				"GDN_TW_WorldViewer";
constexpr auto THEWORLD_WORLD_VIEWPORT_CONTAINER_NODE_NAME =	"GDN_TW_WorldViewportContainer";
constexpr auto THEWORLD_WORLD_VIEWPORT_NODE_NAME =				"GDN_TW_WorldViewport";
constexpr auto THEWORLD_HUD_CONTROLS_NODE_NAME =				"GDN_TW_HudControls";
constexpr auto THEWORLD_CAMERA_NODE_NAME =						"GDN_TW_Camera";
constexpr auto THEWORLD_EDIT_MODE_UI_CONTROL_NAME =				"GDN_TW_EditModeUI";
constexpr auto THEWORLD_MAP_VIEWER_NODE_NAME =					"GDN_TW_MapViewer";
constexpr auto THEWORLD_MAP_VIEWPORT_CONTAINER_NODE_NAME =		"GDN_TW_MapViewportContainer";
constexpr auto THEWORLD_MAP_VIEWPORT_NODE_NAME =				"GDN_TW_MapViewport";
constexpr auto THEWORLD_MAP_NODE_NAME =							"GDN_TW_Map";
constexpr auto THEWORLD_MAP_CAMERA_NODE_NAME =					"GDN_TW_MapCamera";
//constexpr auto THEWORLD_POST_PROCESSING_UNDER_WATER_EFFECT_NODE = "PostProcessingUnderWaterEffect";

//constexpr auto THEWORLD_MEMORY_OPTIMIZATION = false;

namespace TheWorld_MapManager
{
	class MapManager;
}

namespace godot
{
	class GridVertex;
	class GDN_TheWorld_Globals;
	class GDN_TheWorld_Viewer;

	enum class TheWorldStatus
	{
		error = -1,
		uninitialized = 0,
		initialized = 1,
		connectedToServer = 2,
		sessionInitialized = 3,
		worldDeployInProgress = 4,
		minimalWorldDeployed = 5,
		worldDeployed = 6,
		worldUnDeployInProgress = 100
	};

	static bool equal(Vector3 v1, Vector3 v2, const float epsilon = 0.00001)
	{
		return ::equal((float)v1.x, (float)v2.x, epsilon) && ::equal((float)v1.y, (float)v2.y, epsilon) && ::equal((float)v1.z, (float)v2.z, epsilon);
	}
	
	class GDN_TheWorld_Globals_Client : public TheWorld_ClientServer::ClientInterface
	{
	public:
		GDN_TheWorld_Globals_Client(GDN_TheWorld_Globals* globals, plog::Severity sev);

		void MapManagerSetLogMaxSeverity(plog::Severity sev);
		void ServerInitializeSession(bool isInEditor, plog::Severity sev);
		void MapManagerGetQuadrantBuffer(bool isInEditor, float cameraX, float cameraY, float cameraZ, float cameraYaw, float cameraPitch, float cameraRoll, float lowerXGridVertex, float lowerZGridVertex, int anchorType, int numVerticesPerSize, float gridStepInWU, int level, bool setCamera, float cameraDistanceFromTerrainForced, std::string meshId);
		void MapManagerSync(bool isInEditor, bool inGameEditMode, size_t numVerticesPerSize, float gridStepInWU, std::string& quadrants, std::string& mapTextureRects);
		void MapManagerUploadQuadrantBuffer(bool isInEditor, float lowerXGridVertex, float lowerZGridVertex, int numVerticesPerSize, float gridStepInWU, int level, std::string buffer, int32_t numQuadrantsPerSize, float quadrantGlobalSize, float quadrantWorldSize, bool regenOnServer);
		void MapManagerUploadGenerationQuadrantOverrides(bool isInEditor, int numVerticesPerSize, float gridStepInWU, int level, std::string& buffer);
		void MapManagerDeployLevel(bool isInEditor, int level, size_t numVerticesPerSize, float gridStepInWU, bool setCamera, float cameraX, float cameraY, float cameraZ, float cameraDistanceFromTerrainForced, float cameraYaw, float cameraPitch, float cameraRoll);
		void MapManagerDeployWorld(bool isInEditor, int level, size_t numVerticesPerSize, float gridStepInWU, bool setCamera, float cameraX, float cameraY, float cameraZ, float cameraDistanceFromTerrainForced, float cameraYaw, float cameraPitch, float cameraRoll);
		void MapManagerUndeployWorld(bool isInEditor);
		void MapManagerUploadTextureRects(bool isInEditor, bool inGameEditMode, size_t numVerticesPerSize, float gridStepInWU, std::string& mapTextureRects);
		void MapManagerCheckTextureRects(bool isInEditor, bool inGameEditMode, size_t numVerticesPerSize, float gridStepInWU, std::string& mapTextureRects);
		virtual bool quitting(void);

	private:
		//GDN_TheWorld_Globals* Globals(bool useCache);

	private:
		GDN_TheWorld_Globals* m_globals;
	};


	class GDN_TheWorld_Globals : public Node, public TheWorld_ClientServer::ClientCallback
	{
		GDCLASS(GDN_TheWorld_Globals, Node)

		const float c_splitScale = 2.0F;	// 21/05/2024
		//const float c_splitScale = 1.0F;
		//const float c_splitScale = 2.0F;
		//const float c_splitScale = 1.5F;

	public:
		//static const std::string c_groundTexturesDir;
		//static const std::string c_albedo_bump_file_ext;
		//static const std::string c_normal_roughness_file_ext;

	protected:
		static void _bind_methods();
		void _notification(int p_what);
		void _init(void);

	public:
		static std::string moduleLoadPath(void);
		static std::string configFilePath(void);
		static void printGlobalShaderParameters(void);
		static bool isAlbedoDisplTexture(std::string filename);
		static bool isNormalRoughnessTexture(std::string filename);
		static bool isImageExt(std::string filename);
		static bool isAlbedoTexture(std::string filename);
		static bool isNormalTexture(std::string filename);
		static bool isRoughnessTexture(std::string filename);
		static bool isDisplacementTexture(std::string filename);
		static bool isAmbientOcclusionTexture(std::string filename);
		static bool isTexturePreview(std::string filename);

	public:
		const static Color g_color_white;
		const static Color g_color_red;
		const static Color g_color_dark_red;
		const static Color g_color_red_salmon;
		const static Color g_color_pink;
		const static Color g_color_light_pink;
		const static Color g_color_pink_amaranth;
		const static Color g_color_pink_bisque;
		const static Color g_color_pink_cerise;
		const static Color g_color_green;
		const static Color g_color_green1;
		const static Color g_color_pale_green;
		const static Color g_color_light_green;
		const static Color g_color_darksea_green;
		const static Color g_color_aquamarine_green;
		const static Color g_color_blue;
		const static Color g_color_yellow;
		const static Color g_color_yellow_transparent;
		const static Color g_color_yellow_almond;
		const static Color g_color_yellow_amber;
		const static Color g_color_yellow_apricot;
		const static Color g_color_yellow_apricot_transparent;
		const static Color g_color_cyan;
		const static Color g_color_light_cyan;
		const static Color g_color_black;

		enum class ChunkDebugMode
		{
			DoNotSet = -1,
			NoDebug = 0,
			WireframeOnAABB = 1,
			WireframeSquare = 2
		};

		static ChunkDebugMode rotateChunkDebugMode(ChunkDebugMode mode)
		{
			//if (mode == GDN_TheWorld_Globals::ChunkDebugMode::NoDebug)
			//	return GDN_TheWorld_Globals::ChunkDebugMode::WireframeOnAABB;
			//if (mode == GDN_TheWorld_Globals::ChunkDebugMode::WireframeOnAABB)
			//	return GDN_TheWorld_Globals::ChunkDebugMode::WireframeSquare;
			//if (mode == GDN_TheWorld_Globals::ChunkDebugMode::WireframeSquare)
			//	return GDN_TheWorld_Globals::ChunkDebugMode::NoDebug;
			//else
			//	return GDN_TheWorld_Globals::ChunkDebugMode::DoNotSet;
			if (mode == GDN_TheWorld_Globals::ChunkDebugMode::NoDebug)
				return GDN_TheWorld_Globals::ChunkDebugMode::WireframeOnAABB;
			if (mode == GDN_TheWorld_Globals::ChunkDebugMode::WireframeOnAABB)
				return GDN_TheWorld_Globals::ChunkDebugMode::NoDebug;
			else
				return GDN_TheWorld_Globals::ChunkDebugMode::DoNotSet;

		}

		GDN_TheWorld_Globals();
		~GDN_TheWorld_Globals();
		void init(bool isInEditor);
		void preDeinit(void);
		bool canDeinit(void);
		void deinit(void);
		[[nodiscard]] bool initialized(void) const
		{
			return m_initialized;
		}
		void printParameterInfo(void);
		void connectToServer(void);
		bool connectedToServer(void);
		void prepareDisconnectFromServer(void);
		bool canDisconnectFromServer(void);
		void disconnectFromServer(void);
		[[nodiscard]] bool quitting(void) const
		{
			return m_quitting;
		}

		static std::string getClientDataDir(void);
		godot::String getCacheDir(int level);
		godot::String getConfigFilename(int level);
		std::string getGroundJsonFilePath(void);


		virtual void replyFromServer(TheWorld_ClientServer::ClientServerExecution& reply) override;
		
		[[nodiscard]] enum TheWorldStatus status(void) const
		{
			return m_status;
		}
		[[nodiscard]] bool statusError(void) const
		{
			return status() == TheWorldStatus::error;
		}
		[[nodiscard]] bool statusUninitialized(void) const
		{
			return status() == TheWorldStatus::uninitialized;
		}
		[[nodiscard]] bool statusInitialized(void) const
		{
			return status() == TheWorldStatus::initialized;
		}
		[[nodiscard]] bool statusConnectedToServer(void) const
		{
			return status() == TheWorldStatus::connectedToServer;
		}
		[[nodiscard]] bool statusSessionInitialized(void) const
		{
			return status() == TheWorldStatus::sessionInitialized;
		}
		[[nodiscard]] bool statusWorldDeployInProgress(void) const
		{
			return status() == TheWorldStatus::worldDeployInProgress;
		}
		[[nodiscard]] bool statusMinimalWorldDeployed(void) const
		{
			return status() == TheWorldStatus::minimalWorldDeployed;
		}
		[[nodiscard]] bool statusWorldDeployed(void) const
		{
			return status() == TheWorldStatus::worldDeployed;
		}
		[[nodiscard]] bool statusWorldUnDeployInProgress(void) const
		{
			return status() == TheWorldStatus::worldUnDeployInProgress;
		}
		void setStatus(enum TheWorldStatus status);
		[[nodiscard]] int get_status(void) const
		{
			return (int)status();
		}
		void set_status(int status)
		{
			setStatus((enum TheWorldStatus)status);
		}

		std::string statusStr(enum TheWorldStatus status)
		{
			std::string s = "NotDefined";
			switch (status)
			{
				case TheWorldStatus::error:
				{
					s = "error";
				}
				break;
				case TheWorldStatus::uninitialized:
				{
					s = "uninitialized";
				}
				break;
				case TheWorldStatus::initialized:
				{
					s = "initialized";
				}
				break;
				case TheWorldStatus::connectedToServer:
				{
					s = "connectedToServer";
				}
				break;
				case TheWorldStatus::sessionInitialized:
				{
					s = "sessionInitialized";
				}
				break;
				case TheWorldStatus::worldDeployInProgress:
				{
					s = "worldDeployInProgress";
				}
				break;
				case TheWorldStatus::minimalWorldDeployed:
				{
					s = "minimalWorldDeployed";
				}
				break;
				case TheWorldStatus::worldDeployed:
				{
					s = "worldDeployed";
				}
				break;
				case TheWorldStatus::worldUnDeployInProgress:
				{
					s = "worldUnDeployInProgress";
				}
				break;
			}

			return s;
		}

		//
		// Godot Standard Functions
		//
		virtual void _ready(void) override;
		virtual void _process(double _delta) override;
		virtual void _input(const Ref<InputEvent>& event) override;

		void debugPrint(String message, bool godotPrint = true)
		{
			if (isDebugEnabled())
			{
				String editor_string = "";
				if (IS_EDITOR_HINT())
					editor_string = "***EDITOR*** ";
				String msg = "DEBUG - " + editor_string + message;
				if (godotPrint)
					godot::UtilityFunctions::print(msg);
				godot::PackedByteArray array = msg.to_ascii_buffer();
				std::string m((char*)array.ptr(), array.size());
				//std::string m = msg.utf8().get_data();
				PLOG_DEBUG << m;
			}
		}

		void warningPrint(String message, bool godotPrint = true)
		{
			String editor_string = "";
			if (IS_EDITOR_HINT())
				editor_string = "***EDITOR*** ";
			String msg = "WARNING - " + editor_string + message;
			if (godotPrint)
				godot::UtilityFunctions::print(msg);
			godot::PackedByteArray array = msg.to_ascii_buffer();
			std::string m((char*)array.ptr(), array.size());
			//std::string m = msg.utf8().get_data();
			PLOG_WARNING << m;
		}

		void errorPrint(String message, bool godotPrint = true)
		{
			String editor_string = "";
			if (IS_EDITOR_HINT())
				editor_string = "***EDITOR*** ";
			String msg = "ERROR - " + editor_string + message;
			if (godotPrint)
				godot::UtilityFunctions::print(msg);
			godot::PackedByteArray array = msg.to_ascii_buffer();
			std::string m((char*)array.ptr(), array.size());
			//std::string m = msg.utf8().get_data();
			PLOG_ERROR << m;
		}

		void infoPrint(String message, bool godotPrint = true)
		{
			String editor_string = "";
			//static godot::Engine* engine = godot::Engine::get_singleton();
			//if (engine->is_editor_hint())
			if (IS_EDITOR_HINT())
				editor_string = "***EDITOR*** ";
			String msg = "INFO - " + editor_string + message;
			GDN_TheWorld_Globals::print(msg, godotPrint);
		}
		
		void print(String message, bool godotPrint = true)
		{
			if (godotPrint)
				godot::UtilityFunctions::print(message);
			godot::PackedByteArray array = message.to_ascii_buffer();
			std::string m((char*)array.ptr(), array.size());
			//std::string m = message.utf8().get_data();
			PLOG_INFO << m;
		}

		GDN_TheWorld_Globals* Globals(bool useCache = true)
		{
			return this;
		}
			
		static godot::Error connectSignal(godot::Node* node, godot::String nodeType, godot::String signal, godot::Object* callableObject, godot::String callableMethod, godot::Variant custom1 = "", godot::Variant custom2 = "", godot::Variant custom3 = "");
		
		bool isEngineInEditor()
		{
			godot::Engine* engine = godot::Engine::get_singleton();
			return engine->is_editor_hint();
			//return m_isInEditor;	// it should be fixed in https://github.com/godotengine/godot/pull/77633 commit 31/05
		}

		bool resize(int chunkSizeShift, int heightmapResolutionShift, bool force = false);

		// WORLD GRID
		// The world is rapresented by a grid map (World Grid) streamed from external source which defines also the distance of each vertex of the grid map in WUs. Such a grid is a flat grid of vertices whose elevations
		//		are contained in a heightmap.
		// 
		// THE HEIGHTMAP: ELEVATIONS
		// The elevations are contained in a heightmap (for shader purposes) each for every vertex of the World Grid. The side of the heightmap has a number of vertices (heightmapResolution) which is multiple of the number
		//		of vertices of every chunk (numVerticesPerChuckSide); all th vertices of the heightmap relate to a quad tree of chunks and such vertices don't know about their positions in global coordinate system but
		//		only to their relative position in the chunk: to compute it, it is necessary to know the chunk position in global coords and its lod (which expresses how the vertices are spaced in number of World Grid vertices).
		//
		// CHUNKS AND QUADS
		// The world is subdivided in chunks by one or more mesh : 1 mesh for every chunk which contains the grid of vertices whose elevations are all contained in a heightmap (mostly in a part of it only at lower resolution
		//		there is only a chunk in which tge vertices are more spaced).
		// The world is subdivided in chunks organized in quads which means that every chunk can be split in 4 chunk (upper-left, upper-right, lesser-left, lesser-right) at every split the lod value is decremented by 1
		//		until lod value = 0 at which the chunk has the most defined mesh while at lod = numLods - 1 has the less defined mesh.
		//		Every chunks contain a mesh which contains the grid of vertices whose elevations are all contained in a heightmap (mostly in a part of it only at lower resolution there is only a chunk in which the vertices
		//		are more spaced).
		//		Every chunk has a fixed number of vertices for every side at every lod (numVerticesPerChuckSide), at higher lods the vertices are more spaced (in terms of World Grid vertices), at lod 0 the vertices are at
		//		the maximum density. The lod value is an index whose range is from 0 (the maximum level of details in which the vertex are less spaced and the details are more defined at his level the highest number of
		//		chunk is required to fullfill the elevation heightmap and the granularity of the vertices is the same of the World Grid) to max depth (maxDepth) = number of lods (numLods) - 1 (the maximum value of the index
		//		which matches the less defined mesh in which the vertices are more spaced and only 1 chunk is required to cover the elevation hryghtmap).
		//		The meshes of the chunks are expressed in local coord and the chunk is responsible to position them in he real world knowing their positions in global coordinate system.
		//
		// IN SHORT
		// In short: meshes and hryghtmap are expressed in local coordinate system, the heightmap is related to a quad tree of chunks and the chunks know the position aof every mesh in global coordinate system as the shaders know
		//		the elvation of every vertex in the heightmap (???)
		// At maximum lod (numLods - 1) the world is rapresented by a single chunk/mesh which can be split until lod = 0 for the maximun number of chunks, the point is that not every chunk of the world rapresentaion are at the
		//		same lod : the nearest are at maximun lod (lod value = 0), the farther at lod = numLods - 1
		// The maximum lod value (lodMaxDepth) is the maximum number of split - 1 that can be done so that all the vertices of all the chunks can be contained in the heightmap : it is computed as the power of 2 of the maximum number
		//		of chunks of a side of the heightmap (heightmapResolution / numVerticesPerChuckSide), the number of lods (numLods) is equal to lodMaxDepth + 1

		// Exponent of 2 of the number of vertices of the side of a quadrant (-1): number of vertices of a quadrant = 2^THEWORLD_VIEWER_CHUNK_SIZE_SHIFT + 1
		size_t heightmapResolutionShift(void)
		{
			return THEWORLD_VIEWER_HEIGHTMAP_RESOLUTION_SHIFT;
		}

		// Number of vertices of the side of a chunk (-1) which is fixed (not a function of the lod) and is a multiple of 2
		[[nodiscard]] int numVerticesPerChuckSide(void) const
		{
			if (m_numVerticesPerChuckSide == 0)
			{
				PLOG_DEBUG << "Ahi ahi m_numVerticesPerChuckSide == 0";
			}
			return m_numVerticesPerChuckSide; /* m_numVerticesPerChuckSide ==> 32 con THEWORLD_VIEWER_CHUNK_SIZE_SHIFT = 5, 16 con THEWORLD_VIEWER_CHUNK_SIZE_SHIFT = 4, 8 con THEWORLD_VIEWER_CHUNK_SIZE_SHIFT = 3 */
		}	// Chunk num vertices -1
		
		// m_mapManager->gridStepInWU();
		[[nodiscard]] float gridStepInWU(void) const;
		std::string getMapName(void);
			
		[[nodiscard]] size_t numVerticesPerQuadrantSize(void) const
		{
			return (size_t)heightmapResolution() + 1;
		}
		
		// Number of vertices of the side of the heightmap (-1) with the elevations which is fixed and is a multiple of the number of vertices of the side of a chunk (numVerticesPerChuckSide) and is for this a multiple of 2 too
		[[nodiscard]] int heightmapResolution(void) const
		{ 
			return m_heightmapResolution; /* m_heightmapResolution = 1024 con THEWORLD_VIEWER_HEIGHTMAP_RESOLUTION_SHIFT = 10, m_heightmapResolution = 2048 con THEWORLD_VIEWER_HEIGHTMAP_RESOLUTION_SHIFT = 11 */
		}	// Resolution of the heightmap = num point of the heightmap -1;
		// Size of the heightmap in WUs
		[[nodiscard]] float heightmapSizeInWUs(void) const
		{
			return heightmapResolution() * gridStepInWU();
		}

		// Max value of the lod index (numLods - 1)
		[[nodiscard]] int lodMaxDepth(void) const
		{	
			return m_lodMaxDepth; /* m_lodMaxDepth = 5 con THEWORLD_VIEWER_CHUNK_SIZE_SHIFT = 5 e THEWORLD_VIEWER_HEIGHTMAP_RESOLUTION_SHIFT = 10,  m_lodMaxDepth = 6 con THEWORLD_VIEWER_CHUNK_SIZE_SHIFT = 5 e THEWORLD_VIEWER_HEIGHTMAP_RESOLUTION_SHIFT = 11 */
		}

		// Max number of quad split that can be done until the the granularity of the vertices is the same of the World Grid map and of the heightmap (lodMaxDepth + 1)
		[[nodiscard]] int numLods(void) const
		{ 
			return m_numLods; /* m_numLods = 6 m_lodMaxDepth = 5 */
		}

		// The number of chunks required to cover every side of the heightmap at the specified lod value
		[[nodiscard]] int numChunksPerHeightmapSide(int lod) const
		{
			assert(!(lod < 0 || lod > lodMaxDepth()));
			if (lod < 0 || lod > lodMaxDepth())
				return -1;
			int numVertices = numVerticesPerChuckSide();
			if (numVertices <= 0)
				return 0;
			return (heightmapResolution() / numVertices) >> lod;
		}
		
		// The number of World Grid vertices (-1) or heightmap vertices (-1) which separate the vertices of the mesh at the specified lod value
		[[nodiscard]] int strideInWorldGrid(int lod) const
		{
			return gridStepInVertices(lod);
		}
		[[nodiscard]] int gridStepInVertices(int lod) const
		{
			assert(!(lod < 0 || lod > lodMaxDepth()));
			if (lod < 0 || lod > lodMaxDepth())
				return -1;
			//int ret = heightmapResolution() / (numChunksPerHeightmapSide(lod) * numVerticesPerChuckSide());
			//int ret1 = 1 << lod;
			//assert(ret == ret1);
			return (1 << lod);
		}

		// The number of World Units which separate the vertices of the mesh at the specified lod value
		[[nodiscard]] float strideInWorldGridWUs(int lod) const
		{
			return gridStepInHeightmapWUs(lod);
		}
		[[nodiscard]] float gridStepInHeightmapWUs(int lod) const
		{
			assert(!(lod < 0 || lod > lodMaxDepth()));
			if (lod < 0 || lod > lodMaxDepth())
				return -1;
			return (gridStepInVertices(lod) * gridStepInWU());
		}

		[[nodiscard]] float splitScale(void) const
		{
			return c_splitScale;
		}

		[[nodiscard]] bool isDebugEnabled(void) const
		{ 
			//return m_isDebugEnabled;
			return m_debugLogSeveverity > plog::Severity::info;
		}
		//void setDebugEnabled(bool b = true);
		void setDebugLevel(int sev);

		size_t resolutionForOptimizationLevel(size_t optimizationLevel);
		size_t getMaxTextureOptimizationLevel(void);

		void setAppInError(int errorCode, String errorText)
		{
			godot::PackedByteArray array = errorText.to_ascii_buffer();
			std::string err((char*)array.ptr(), array.size());
			//const char* m = errorText.utf8().get_data();
			_setAppInError(errorCode, err.c_str());
		}
		void _setAppInError(int errorCode, std::string errorText)
		{
			m_lastErrorCode = errorCode;
			m_lastErrorText = errorText;
			m_errorText.push_back(errorText);
			m_bAppInError = true;
			PLOG_ERROR << errorText;
		}
		[[nodiscard]] bool getAppInError(void) const
		{
			return _getAppInError();
		}
		[[nodiscard]] int getAppInErrorCode(void) const
		{
			int lastErrorCode = 0;
			string message;
			_getAppInError(lastErrorCode, message);
			return lastErrorCode;
		}
		[[nodiscard]] String getAppInErrorMsg(void) const
		{
			int lastErrorCode = 0;
			string message;
			_getAppInError(lastErrorCode, message);
			return message.c_str();
		}
		[[nodiscard]] bool _getAppInError(void) const
		{ 
			return m_bAppInError; 
		}
		bool _getAppInError(int& lastErrorCode, std::string& lastErrorText) const
		{
			lastErrorCode = m_lastErrorCode;
			lastErrorText = m_lastErrorText;
			return m_bAppInError;
		}

		GDN_TheWorld_Viewer* Viewer(bool useCache = true);
		[[nodiscard]] GDN_TheWorld_Globals_Client* Client(void) const
		{ 
			return m_client; 
		}

		[[nodiscard]] int getTotElementToInitialize() const
		{
			return (int)m_totElementToInitialize;
		}
		void addElementToInitialize(int num = 1)
		{
			m_totElementToInitialize += num;
		}
		[[nodiscard]] int getNumElementInitialized() const
		{
			return (int)m_numElementInitialized;
		}
		void addNumElementInitialized(int num = 1)
		{
			m_numElementInitialized += num;
		}

		[[nodiscard]] bool getStreamWorld(void) const
		{
			return m_streamWorld;
		}
		void setStreamWorld(bool b);
		bool getParamProfilerActive(void)
		{
			return TheWorld_Utils::Profiler::isActive();
		}
		void setParamProfilerActive(bool b);
		//bool getParamCacheTerrainImages(void)
		//{
		//	return m_paramCacheTerrainImages;
		//}
		//void setParamCacheTerrainImages(bool b);
		//bool getParamCacheTerrainTexturesAsync(void)
		//{
		//	return m_paramCacheTerrainTexturesAsync;
		//}
		//void setParamCacheTerrainTexturesAsync(bool b);
		//bool getParamCacheHeightsForInvisibleQuadrants(void)
		//{
		//	return m_paramCacheHeightsForInvisibleQuadrants;
		//}
		//void setParamCacheHeightsForInvisibleQuadrants(bool b);
		//bool getParamCacheHeightsForLowResQuadrants(void)
		//{
		//	return m_paramCacheHeightsForLowResQuadrants;
		//}
		//void setParamCacheHeightsForLowResQuadrants(bool b);
		[[nodiscard]] float getParamThresholdCacheHeights(void) const
		{
			return m_paramThresholdCacheHeights;
		}
		void setParamThresholdCacheHeights(float f);
		[[nodiscard]] bool getParamForceHiResCollisionInfo(void) const
		{
			return m_paramForceHiResCollisionInfo;
		}
		void setParamForceHiResCollisionInfo(bool b);
		[[nodiscard]] bool getParamDisableTerrainCollisions(void) const
		{
			return m_paramDisableTerrainCollisions;
		}
		void setParamDisableTerrainCollisions(bool b);
		[[nodiscard]] float getRefreshQuadrantTreeThreshold(void) const
		{
			float factor = getParamRefreshQuadrantsFactor();
			if (factor == 0)
				return 0;
			else
				return heightmapSizeInWUs() * factor;
		}
		[[nodiscard]] float getParamRefreshQuadrantsFactor(void) const
		{
			return m_paramRefreshQuadrantsFactor;
		}
		void setParamRefreshQuadrantsFactor(float f);
		[[nodiscard]] float getRefreshChunkLodThreshold(void) const
		{
			float factor = getParamRefreshChunksFactor();
			if (factor == 0)
				return 0;
			else
				return  (numVerticesPerChuckSide() * gridStepInHeightmapWUs(0)) * factor;
		}
		[[nodiscard]] float getParamRefreshChunksFactor(void) const
		{
			return m_paramRefreshChunksFactor;
		}
		void setParamRefreshChunksFactor(float f);
		[[nodiscard]] float getParamThresholdForGlobalmap(void) const
		{
			return m_paramThresholdForGlobalmap;
		}
		void setParamThresholdForGlobalmap(float f);
		[[nodiscard]] float getParamThresholdForMapTextureOptimization(void) const
		{
			return m_paramThresholdForMapTextureOptimization;
		}
		void setParamThresholdForMapTextureOptimization(float f);
		[[nodiscard]] float getParamTextureOptimizationIncrementFactor(void) const
		{
			return m_paramTextureOptimizationIncrementFactor;
		}
		void setParamTextureOptimizationIncrementFactor(float f);
		[[nodiscard]] int64_t getParamTextureOptimizationResolutionIncrement(void) const
		{
			return m_paramTextureOptimizationResolutionIncrement;
		}
		void setParamTextureOptimizationResolutionIncrement(int64_t f);
		[[nodiscard]] int64_t getParamOriginShiftFactor(void) const
		{
			return m_paramOriginShiftFactor;
		}
		void setParamOriginShiftFactor(int64_t f);
		[[nodiscard]] bool getParamShowSea(void) const
		{
			return m_paramShowSea;
		}
		void setParamShowSea(bool b);
		[[nodiscard]] bool getParamShowFog(void) const
		{
			return m_paramShowFog;
		}
		void setParamShowFog(bool b);
		[[nodiscard]] bool getParamShowSeaChanged(void) const
		{
			return m_paramShowSeaChanged;
		}
		void setParamShowSeaChanged(bool b);
		[[nodiscard]] bool getParamShowTerrain(void) const
		{
			return m_paramShowTerrain;
		}
		void setParamShowTerrain(bool b);
		[[nodiscard]] bool getParamShowTerrainChanged(void) const
		{
			return m_paramShowTerrainChanged;
		}
		void setParamShowTerrainChanged(bool b);
		[[nodiscard]] bool getParamShowFogChanged(void) const
		{
			return m_paramShowFogChanged;
		}
		void setParamShowFogChanged(bool b);
		[[nodiscard]] bool getParamShowChunks(void) const
		{
			return m_paramShowChunks;
		}
		void setParamShowChunks(bool f);
		[[nodiscard]] bool getParamShowWireframe(void) const
		{
			return m_paramShowWireframe;
		}
		void setParamShowWireframe(bool f);

		void setParamCheckNeedBlending(bool b);
		void setParamFullCheckBlend(bool b);
		[[nodiscard]] bool getParamFullCheckBlend(void) const;

		[[nodiscard]] bool checkNeedBlending(void) const;

		//int64_t getParamDepthQuadWithCollisionInfo(void)
		//{
		//	return m_paramDepthQuadWithCollisionInfo;
		//}
		//void setParamDepthQuadWithCollisionInfo(int64_t f);
		[[nodiscard]] bool getParamElevationZero(void) const
		{
			return m_paramElevationZero;
		}
		void setParamElevationZero(bool f);

		[[nodiscard]] float getParamFogDistanceFactor(void) const
		{
			return m_paramFogDistanceFactor;
		}
		void setParamFogDistanceFactor(float f);

		void setDebugTextureOverflow(bool b)
		{
			m_debugTextureOverflow = b;
		}
		[[nodiscard]] bool getDebugTextureOverflow(void) const
		{
			return m_debugTextureOverflow;
		}
		void setTextureOverflowSize(float f)
		{
			m_textureOverflowSize = f;
		}
		[[nodiscard]] float getTextureOverflowSize(void) const
		{
			return m_textureOverflowSize;
		}
		
		void setSplatmapOverflowSize(float f)
		{
			m_splatmapOverflowSize = f;
		}
		[[nodiscard]] float getSplatmapOverflowSize(void) const
		{
			return m_splatmapOverflowSize;
		}

		uint64_t elapsedFromStart(void)
		{
			if (m_startTime == 0)
				m_startTime = godot::Time::get_singleton()->get_ticks_msec();

			return godot::Time::get_singleton()->get_ticks_msec() - m_startTime;
		}

		double elapsedFromStartInSeconds(void)
		{
			return double(elapsedFromStart()) / 1000;
		}

		double internalTimeInSeconds(double _delta)
		{
			m_startInternalTimeInSeconds += _delta;
			return m_startInternalTimeInSeconds;
		}

		[[nodiscard]] double shaderParamGlobalTimeApplied(void) const
		{
			return m_shaderGlobalTimeApplied;
		}
		void shaderParamGlobalTimeApplied(double d);

		[[nodiscard]] bool loadingScreen(void) const
		{
			return m_loadingScreen;

		}
		void loadingScreen(bool b)
		{
			m_loadingScreen = b;

		}
		void setLoadingScreen(bool b)
		{
			loadingScreen(b);
		}

		[[nodiscard]] bool loadingScreenExitOnFullWorldDeploy(void) const
		{
			return m_loadingScreenExitOnFullWorldDeploy;
		}
		void loadingScreenExitOnFullWorldDeploy(bool b)
		{
			m_loadingScreenExitOnFullWorldDeploy = b;

		}
		void setLoadingScreenExitOnFullWorldDeploy(bool b)
		{
			loadingScreenExitOnFullWorldDeploy(b);
		}
		
		[[nodiscard]] godot::Node3D* getWorldMainNode(void) const
		{
			return m_pWorldMainNode;
		}
		void setWorldMainNode(godot::Node3D* pNode)
		{
			m_pWorldMainNode = pNode;
		}

		[[nodiscard]] bool debugBuild(void) const
		{
#ifdef _DEBUG
			return true;
#else
			return false;
#endif // _DEBUG
		}

		// DEBUG
		//static size_t s_num;
		//static size_t s_elapsed1;
		//static size_t s_elapsed2;
		//static size_t s_elapsed3;
		//static size_t s_elapsed4;
		//static size_t s_elapsed5;

	public:
		static const std::string s_albedo_displ_ext;
		static const std::string s_normal_roughness_ext;

	private:
		static std::string s_moduleLoadPath;
		static std::string s_configFilePath;
		static std::recursive_mutex s_internalMutex;

		bool m_initialized;
		godot::Node3D* m_pWorldMainNode = nullptr;
		bool m_quitting;
		bool m_ready;
		enum TheWorldStatus m_status;
		TimerMs m_statusChangeClock;
		//bool m_isDebugEnabled = DEFAULT_DEBUG_ENABLED;
		plog::Severity m_debugLogSeveverity = PLOG_DEFAULT_LEVEL;
		int m_chunkSizeShift;
		int m_heightmapResolutionShift;
		int m_numVerticesPerChuckSide;
		int m_heightmapResolution;
		int m_lodMaxDepth;
		int m_numLods;
		//TheWorld_MapManager::MapManager *m_mapManager;
		bool m_bAppInError;
		int m_lastErrorCode;
		std::string m_lastErrorText;
		std::vector<std::string> m_errorText;
		float m_gridStepInWU;
		std::string m_mapName;
		GDN_TheWorld_Globals_Client* m_client;
		bool m_isInEditor;

		size_t m_totElementToInitialize;
		size_t m_numElementInitialized;

		bool m_debugTextureOverflow = false;
		float m_textureOverflowSize = 0.0f;
		float m_splatmapOverflowSize = 0.0f;
		
		// Node cache
		GDN_TheWorld_Viewer* m_viewer = nullptr;

		uint64_t m_startTime = 0;
		double m_startInternalTimeInSeconds = 0;
		double m_shaderGlobalTimeApplied = 0;

		// Node parameters
		bool m_streamWorld = THEWORLD_DEFAULT_STREAM_WORLD;
		//bool m_paramCacheTerrainImages = THEWORLD_DEFAULT_CACHE_TERRAIN_IMAGES;
		//bool m_paramCacheTerrainTexturesAsync = THEWORLD_DEFAULT_CACHE_TERRAIN_TEXTURES_ASYNC;
		//bool m_paramCacheHeightsForInvisibleQuadrants = THEWORLD_DEFAULT_CACHE_HEIGHTS_FOR_INVISIBLE_QUADRANTS;
		//bool m_paramCacheHeightsForLowResQuadrants = THEWORLD_DEFAULT_CACHE_HEIGHTS_FOR_LOWRES_QUADRANTS;
		float m_paramThresholdCacheHeights = THEWORLD_DEFAULT_THRESHOLD_CACHE_HEIGHTS;
		bool m_paramForceHiResCollisionInfo = THEWORLD_DEFAULT_FORCE_HIRES_COLLISION_INFO;
		bool m_paramDisableTerrainCollisions = THEWORLD_DEFAULT_DISABLE_TERRAIN_COLLISIONS;
		float m_paramRefreshQuadrantsFactor = THEWORLD_DEFAULT_REFRESH_QUADRANTS_FACTOR;		// 1 ==> very low rate of refresh, the higher the more frequent the refresh is
		float m_paramRefreshChunksFactor = THEWORLD_DEFAULT_REFRESH_CHUNKS_FACTOR;		// 1 ==> very low rate of refresh, the higher the more frequent the refresh is
		float m_paramThresholdForGlobalmap = THEWORLD_DEFAULT_THRESHOLD_FOR_GLOBALMAP;
		float m_paramThresholdForMapTextureOptimization = THEWORLD_DEFAULT_THRESHOLD_FOR_MAP_TEXTURE_OPTIMIZATION;
		float m_paramTextureOptimizationIncrementFactor = THEWORLD_DEFAULT_TEXTURE_OPTIMIZATION_INCREMENT_FACTOR;
		int64_t m_paramTextureOptimizationResolutionIncrement = THEWORLD_DEFAULT_TEXTURE_OPTIMIZATION_RESOLUTION_INCREMENT;
		int64_t m_paramOriginShiftFactor = THEWORLD_DEFAULT_ORIGIN_SHIFT_FACTOR;
		bool m_paramShowSea = THEWORLD_DEFAULT_SHOW_SEA;
		bool m_paramShowSeaChanged = false;
		bool m_paramShowFog = THEWORLD_DEFAULT_SHOW_FOG;
		bool m_paramShowFogChanged = false;
		bool m_paramShowTerrain = THEWORLD_DEFAULT_SHOW_TERRAIN;
		bool m_paramShowTerrainChanged = false;
		bool m_paramShowChunks = THEWORLD_DEFAULT_SHOW_CHUNKS;
		bool m_paramShowWireframe = THEWORLD_DEFAULT_SHOW_WIREFRAME;
		bool m_paramElevationZero = false;
		float m_paramFogDistanceFactor = THEWORLD_DEFAULT_FOG_DISTANCE_FACTOR;
		bool m_loadingScreen = true;
		bool m_loadingScreenExitOnFullWorldDeploy = true;
		//int64_t m_paramDepthQuadWithCollisionInfo = THEWORLD_DEFAULT_DEPTH_QUAD_WITH_COLLISION_INFO;
		int m_profilerActivated = -1;
		bool m_checkNeedBlending = false;
		bool m_fullCheckBlend = false;
	};
}

#define THEWORLD_VIEWER_GENERIC_ERROR				1

