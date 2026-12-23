#pragma once

#include <map>
#include <vector>
#include <array>
#include <memory>
#include <ctime>

#include "Chunk.h"
#include "Collider.h"
//#include <Utils.h>
#include "Tools.h"

#pragma warning(push, 0)
#include <godot_cpp/classes/image_texture.hpp>
#include <godot_cpp/classes/shader_material.hpp>
#include <godot_cpp/classes/sub_viewport.hpp>
#include <godot_cpp/classes/texture2d.hpp>
#include <godot_cpp/classes/compressed_texture2d.hpp>
#include <godot_cpp/classes/texture2d_array.hpp>
#pragma warning(pop)

#define _DEBUG_AAB	1

constexpr size_t MAX_OPTLVL_INCREMENTS_TO_SHADER = 4;

namespace godot
{
	class GDN_TheWorld_Viewer;
	class GDN_TheWorld_Quadrant;
	class ShaderTerrainData;
	class GDN_TheWorld_MapModder;
	class WorldQuadrantsMap;

	class MapQuadrantImage
	{
	public:
		//enum class Status
		//{
		//	NotSet = -1
		//	, UpdateRequired = 0
		//	//, UpdateInProgress = 1
		//	//, ToDelete = 2
		//};

		MapQuadrantImage(TheWorld_Utils::QuadrantPos& quadrantPos, GDN_TheWorld_Viewer* viewer, size_t optimizationLevel);
		~MapQuadrantImage();

		godot::Ref<godot::Image> getMapImage();
		
		void setMapData(godot::Ref<godot::Image> mapImage);
		
		void refreshDataFromServer(std::string& bufferFromServer, std::string& meshIdFromServer, std::string outMeshIdFromBuffer, bool updateCache);
		
		[[nodiscard]] bool updated() const
		{
			return m_updated;
		}
		void updated(bool b)
		{
			m_updated = b;
		}
		
		//size_t getOptimizationLevel(void) const
		//{
		//	return m_optimizationLevel;
		//}
		[[nodiscard]] int32_t getImageResolution() const
		{
			return m_imageResolution;
		}

		TheWorld_Utils::MeshCacheBuffer& getMeshCacheBuffer();

		void setMeshId(std::string& meshId)
		{
			m_meshId = meshId;
		}
		[[nodiscard]] std::string getMeshId() const
		{
			return m_meshId;
		}

		TheWorld_Utils::QuadrantPos getPos()
		{
			return m_quadrantPos;
		}

		std::time_t getRefreshTime();

		bool lockInternalData();
		void unlockInternalData();

		static godot::Ref<godot::Image> quadrantMapBufferToQuadrantMapImage(TheWorld_Utils::MemoryBuffer& quadrantMapBuffer, size_t numVerticesPerQuadrantSize, size_t imageResolution);

	private:
		//enum class Status m_status = Status::NotSet;
		GDN_TheWorld_Viewer* m_viewer = nullptr;
		TheWorld_Utils::QuadrantPos m_quadrantPos;
		TheWorld_Utils::MeshCacheBuffer m_cache;
		std::string m_meshId;
		bool m_updated = false;
		int64_t m_lastUpdateTime = 0;
		//size_t m_optimizationLevel = 0;		// 0 = 2049, 2 = 513, 4 = 129, 6 = 33
		int32_t m_imageResolution = 0;
		bool m_internalDataLocked;
		std::thread::id m_internalDataLockingTid = std::thread::id();
		std::recursive_mutex m_mtxInternalData;

		// Datas
		godot::Ref<godot::Image> m_mapImage;
		// Datas
	};
	
	enum class QuadType
	{
		NotSet = -1
		, Terrain = 0
		, Sea = 1
		, NotUsed = 2
	};

	
	class Quadrant
	{
		friend class ShaderTerrainData;
		friend class GDN_TheWorld_Viewer;
		friend class GDN_TheWorld_Edit;
		friend class QuadTree;

		//enum class MeshResolutionLevel
		//{
		//	not_set = -1
		//	, low = 0
		//	, high = 1
		//};

		//enum class TexResolutionLevel
		//{
		//	not_set = -1
		//	, low = 0
		//	, med = 1
		//	, high = 2
		//};

		// Manage quadrant lock with a refrence counter, so that if a quadrant is locked multiple times, it will be unlocked only when the last lock is released.
		class InternalQuadrantDataLockHolder
		{
		public:
			InternalQuadrantDataLockHolder(TheWorld_Utils::QuadrantPos pos, GDN_TheWorld_Viewer* viewer, bool lock = true, bool lockOnlyInitializedQuadrants = true);
			InternalQuadrantDataLockHolder(QuadTree* quadTree, bool lock = true, bool lockOnlyInitializedQuadrants = true);
			InternalQuadrantDataLockHolder(Quadrant* quadrant, bool lock = true, bool lockOnlyInitializedQuadrants = true);
			~InternalQuadrantDataLockHolder();
			bool lock();
			void unlock();
			[[nodiscard]] bool lockAcquired() const
			{
				return m_lockAcquired;
			}
			[[nodiscard]] Quadrant* quadrant() const
			{
				return m_quadrant;
			}
			[[nodiscard]] bool quadrantUpdated() const
			{
				return m_quadrantUpdated;
			}
			void quadrantUpdated(bool b)
			{
				m_quadrantUpdated = b;
			}

		private:
			void init(Quadrant* quadrant, bool lock, bool lockOnlyInitializedQuadrants);

		private:
			std::recursive_mutex m_mtx;
			Quadrant* m_quadrant = nullptr;
			bool m_lockAcquired = false;
			int32_t m_numLocks = 0;
			bool m_quadrantUpdated = false;
		};

		class NeighbourQuadrantData
		{
		public:
			[[nodiscard]] bool initialized() const
			{
				return m_initialized;
			}
			void initialized(bool b)
			{
				m_initialized = b;
			}
			[[nodiscard]] bool shaderUpdated() const
			{
				return m_shaderUpdated;
			}
			void shaderUpdated(bool b)
			{
				m_shaderUpdated = b;
			}
			[[nodiscard]] std::string textureLayout() const
			{
				return m_textureLayout;
			}
			godot::Vector4 groundTextureLayers() const
			{
				return m_groundTextureLayers;
			}
			godot::Color getUpperLeftCornerSplatmapTexel() const
			{
				return m_upperLeftCornerSplatmapTexel;
			}
			void init(Quadrant* owningQuadrant, Quadrant* neighbourQuadrant, TheWorld_Utils::QuadrantPos::DirectionSlot neighbourQuadrantDir, TheWorld_Utils::QuadrantPos& owningQuadrantPos);

			//TheWorld_Utils::MemoryBuffer& getSplatmapBorderRow(void)
			//{
			//	return m_splatmapBorderRow;
			//}
			//godot::Ref<godot::Texture2D> getSplatmapBorderRowTexture(void);

			TheWorld_Utils::MemoryBuffer& getInternalHeightmapBorderRow()
			{
				return m_internalHeightmapBorderRow;
			}
			[[nodiscard]] float getHeightmapCorner() const
			{
				return m_heightmapCorner;
			}
			//void freeHeightmapBorderRow(void)
			//{
			//	m_heightmapBorderRow.clear();
			//}

		private:
			Quadrant* m_owningQuadrant = nullptr;
			bool m_initialized = false;
			std::string m_textureLayout;
			godot::Vector4 m_groundTextureLayers;
			godot::Color m_upperLeftCornerSplatmapTexel;
			bool m_shaderUpdated = false;
			float m_heightmapCorner = 0;
			TheWorld_Utils::MemoryBuffer m_internalHeightmapBorderRow;
			std::chrono::system_clock::time_point m_lastHeightmapBorderRefreshTs;
			//TheWorld_Utils::MemoryBuffer m_splatmapBorderRow;
			//std::chrono::system_clock::time_point m_lastSplatmapBorderRefreshTs;
			//// #####
			//TheWorld_Utils::QuadrantPos m_owningQuadrantPos;
			//TheWorld_Utils::QuadrantPos m_neighbourQuadrantPos;
			//// #####
		};

	public:
		Quadrant(TheWorld_Utils::QuadrantPos& quadrantPos, GDN_TheWorld_Viewer* viewer, QuadTree* quadTree);

		~Quadrant();

		THEWORLD_API void populateGridVertices(float cameraX, float cameraY, float cameraZ, float cameraYaw, float cameraPitch, float cameraRoll, bool setCamera, float cameraDistanceFromTerrainForced);

#ifdef REAL_T_IS_DOUBLE
		PackedFloat64Array& getHeightsForCollider(bool reload = true)
#else
		PackedFloat32Array& getHeightsForCollider(bool reload = true)
#endif // REAL_T_IS_DOUBLE
		{
			if (m_heightsForCollider.size() == 0 && reload)
			{
				int numVertices = getPos().getNumVerticesPerSize() * getPos().getNumVerticesPerSize();
				m_heightsForCollider.resize(numVertices);
				my_assert(getFloat32HeightsBuffer().size() == numVertices * sizeof(float));
#ifdef REAL_T_IS_DOUBLE
				float* f = (float*)getFloat32HeightsBuffer().ptr();
				for (int idx = 0; idx < numVertices; idx++)
				{
					m_heightsForCollider.set(idx, (real_t)*f);
					f++;
				}
#else
				memcpy(reinterpret_cast<char*>(m_heightsForCollider.ptrw()), getFloat32HeightsBuffer().ptr(), getFloat32HeightsBuffer().size());
#endif // REAL_T_IS_DOUBLE
			}
			return m_heightsForCollider;
		}

		[[nodiscard]] TheWorld_Utils::QuadrantPos getPos() const
		{
			return m_quadrantPos;
		}
		TheWorld_Utils::QuadrantPos& getInternalPos()
		{
			return m_quadrantPos;
		}

		[[nodiscard]] bool quadrantAtMinLod(enum QuadType type) const;

		//enum class MeshResolutionLevel getMeshResolutionLevel(void);
		//enum class TexResolutionLevel getTexResolutionLevel(void);

		//void clearCachedTexture(void);

		bool isFlushed();

		bool hasHeightsForChunkSplitsAndShaderRendering();
		bool needReloadTerrainDataFromCache();

		void lockInternalDataUntilCompleteProcessExecution(bool b = true);
		[[nodiscard]] bool internalDataLockedUntilCompleteProcessExecution() const;

		void setMeshId(std::string meshId);

		void refreshGridVerticesFromServer(std::string& bufferFromServer, std::string meshIdFromServer, std::string& outMeshIdFromBuffer, bool updateCache);

		void postSetNamedDataBuffer();
		void preSaveNamedDataBuffer();
		void consolidateLevelCurvesInNamedDataBuffer();

		void heightmapChanged();
		//void splatmapChanged(void);

		AABB& getGlobalCoordAABB()
		{
			return m_globalCoordAABB;
		}

		[[nodiscard]] ShaderTerrainData* getShaderTerrainData() const
		{
			return m_shaderTerrainData.get();
		}

		[[nodiscard]] Collider* getCollider() const
		{
			return m_collider.get();
		}

		[[nodiscard]] std::string getMeshId() const
		{
			return m_meshId;
		}

		[[nodiscard]] size_t getIndexFromMap(float posX, float posZ) const;		// 0-based index
		float getAltitudeFromHeightmap(size_t index);
		[[nodiscard]] float getPosXFromHeightmap(size_t index) const;
		[[nodiscard]] float getPosZFromHeightmap(size_t index) const;
		godot::Vector3 getNormal(size_t index, bool& ok);

		//TheWorld_Utils::MemoryBuffer& getFloat16HeightsBuffer(bool reloadFromCache = true)
		//{
		//	if (reloadFromCache and m_float16HeightsBuffer.empty())
		//	{
		//		TheWorld_Utils::GuardProfiler profiler(std::string("Quadrant getFloat16HeightsBuffer 1 ") + __FUNCTION__, "Heightmap16 reload from disk");
		//		TheWorld_Utils::MemoryBuffer terrainEditValuesBuffer;
		//		float minAltitude, maxAltitude;
		//		TheWorld_Utils::MemoryBuffer m_normalsBuffer, m_splatmapBuffer, m_colormapBuffer;
		//		bool ok = m_cache.refreshMapsFromDisk(m_quadrantPos.getNumVerticesPerSize(), m_quadrantPos.getGridStepInWU(), m_meshId, terrainEditValuesBuffer, minAltitude, maxAltitude, m_float16HeightsBuffer, m_float32HeightsBuffer, m_normalsBuffer, m_splatmapBuffer, m_colormapBuffer, m_globalmapBuffer, m_namedDataBuffer, false);
		//	}
		//	return m_float16HeightsBuffer;
		//}

		TheWorld_Utils::MemoryBuffer& getFloat32HeightsBuffer(bool reloadFromCache = true)
		{
			if (reloadFromCache and m_float32HeightsBuffer.empty())
			{
				//if (getPos().isQuadrantTrackedForDebug())
				//{
				//	PLOG_DEBUG << "eccoci";
				//}
				TheWorld_Utils::GuardProfiler profiler(std::string("Quadrant getFloat32HeightsBuffer 1 ") + __FUNCTION__, "Heightmap32 reload from disk");
				TheWorld_Utils::MemoryBuffer terrainEditValuesBuffer;
				float minAltitude, maxAltitude;
				TheWorld_Utils::MemoryBuffer m_normalsBuffer, m_splatmapBuffer, m_colormapBuffer;	// to remove from function declarations of refreshMaps[...]
				m_cache.refreshMapsFromDisk(m_quadrantPos.getNumVerticesPerSize(), m_quadrantPos.getGridStepInWU(), m_meshId, terrainEditValuesBuffer, minAltitude, maxAltitude, m_float32HeightsBuffer, m_normalsBuffer, m_splatmapBuffer, m_colormapBuffer, m_globalmapBuffer, m_namedDataBuffer, false);
			}
			return m_float32HeightsBuffer;
		}

		TheWorld_Utils::MemoryBuffer& getGlobalmapBuffer(bool reloadFromCache = true)
		{
			if (reloadFromCache and m_globalmapBuffer.empty())
			{
				if (!getTerrainEdit()->globalmapNeedRegen())
				{
					TheWorld_Utils::GuardProfiler profiler(std::string("Quadrant getGlobalmapBuffer 1 ") + __FUNCTION__, "Globalmap reload from disk");
					TheWorld_Utils::MemoryBuffer terrainEditValuesBuffer;
					float minAltitude, maxAltitude;
					TheWorld_Utils::MemoryBuffer m_normalsBuffer, m_splatmapBuffer, m_colormapBuffer;	// to remove from function declarations of refreshMaps[...]
					m_cache.refreshMapsFromDisk(m_quadrantPos.getNumVerticesPerSize(), m_quadrantPos.getGridStepInWU(), m_meshId, terrainEditValuesBuffer, minAltitude, maxAltitude, m_float32HeightsBuffer, m_normalsBuffer, m_splatmapBuffer, m_colormapBuffer, m_globalmapBuffer, m_namedDataBuffer, false);
				}
			}
			return m_globalmapBuffer;
		}

		TheWorld_Utils::NamedDataBuffer& getNamedDataBuffer(bool reloadFromCache = true)
		{
			if (reloadFromCache and m_namedDataBuffer.freed())
			{
				TheWorld_Utils::GuardProfiler profiler(std::string("Quadrant getNamedDataBuffer 1 ") + __FUNCTION__, "NamedData reload from disk");
				TheWorld_Utils::MemoryBuffer terrainEditValuesBuffer;
				float minAltitude, maxAltitude;
				TheWorld_Utils::MemoryBuffer m_normalsBuffer, m_splatmapBuffer, m_colormapBuffer;	// to remove from function declarations of refreshMaps[...];
				m_cache.refreshMapsFromDisk(m_quadrantPos.getNumVerticesPerSize(), m_quadrantPos.getGridStepInWU(), m_meshId, terrainEditValuesBuffer, minAltitude, maxAltitude, m_float32HeightsBuffer, m_normalsBuffer, m_splatmapBuffer, m_colormapBuffer, m_globalmapBuffer, m_namedDataBuffer, false);
			}
			return m_namedDataBuffer;
		}

		TheWorld_Utils::LevelCurvesManager& getLevelCurvesManager();

		void resetGlobalmapBuffer(std::string actor);

		TheWorld_Utils::TerrainEdit* getTerrainEdit(bool create = true)
		{
			if (m_terrainEdit == nullptr && create)
			{
				m_terrainEdit = make_unique<TheWorld_Utils::TerrainEdit>();
			}
			return m_terrainEdit.get();
		}

		godot::AABB getGlobalAABB() const;
		
		void setNeedUploadToServer(bool b)
		{
			m_needUploadToServer = b;
		}

		[[nodiscard]] bool needUploadToServer() const
		{
			return m_needUploadToServer;
		}

		bool needSaveToCache(bool& manual) const;

		bool lockInternalData(bool strongLock = true, bool exitOnlyOnLock = false);
		void unlockInternalData();

		[[nodiscard]] bool internalDataLocked() const
		{
			return m_internalDataLocked;
		}

		void sendHeightsToShader(bool b);
		[[nodiscard]] bool sendHeightsToShader() const
		{
			return m_sendHeightsToShader;
		}
		void sendNormalsToShader(bool b);
		[[nodiscard]] bool sendNormalsToShader() const
		{
			return m_sendNormalsToShader;
		}
		void sendSplatmapToShader(bool b);
		[[nodiscard]] bool sendSplatmapToShader() const
		{
			return m_sendSplatmapToShader;
		}
		void sendColorsToShader(bool b);
		[[nodiscard]] bool sendColorsToShader() const
		{
			return m_sendColorsToShader;
		}
		void sendGlobalmapToShader(bool b);
		[[nodiscard]] bool sendGlobalmapToShader() const
		{
			return m_sendGlobalmapToShader;
		}
		void setTextureUpdated(bool b)
		{
			m_texturesUpdated = b;
		}
		[[nodiscard]] bool textureUpdated() const
		{
			return m_texturesUpdated;
		}
		//void setEmpty(bool b)
		//{
		//	m_empty = b;
		//}
		[[nodiscard]] bool empty() const;

		void releaseTerrainValuesMemory(bool visible);

		size_t calcMapMemoryOccupation();
		size_t calcBorderHeightEdgesMemoryOccupation();
		//size_t calcBorderSplatEdgesMemoryOccupation(void);
		[[nodiscard]] size_t calcHeightmap32MemoryOccupation() const;
		//size_t calcNormalmapMemoryOccupation(void);
		//size_t calcSplatmapMemoryOccupation(void);
		[[nodiscard]] size_t calcGlobalmapMemoryOccupation() const;
		//size_t calcColormapMemoryOccupation(void);
		[[nodiscard]] size_t calcTerrainEditMemoryOccupation() const;
		[[nodiscard]] size_t calcColliderHeightsMemoryOccupation() const;

		size_t calcTexMemoryOccupation(size_t& resizedTexMemoryOccupation) const;
		[[nodiscard]] size_t calcResizedTexMemoryOccupation() const;

		[[nodiscard]] std::string getCacheFilePath() const
		{
			return m_cache.getCacheFilePath();
		}

		void checkInternalData(double _delta);

		void setBlendNeededColorInMap();
		void process_checkBlendNeeded(double _delta, bool& heavyCheckBlendExecuted);
		void process_mapModder(double _delta, bool worldQuadrant);
		[[nodiscard]] bool process_blend() const;
		bool mapModdingRequired();
		
		[[nodiscard]] GDN_TheWorld_MapModder* getMapModder() const
		{
			return m_mapModder;
		}
		[[nodiscard]] bool mapModderWorkDone() const
		{
			return m_mapModderWorkDone;
		}
		void mapModderWorkDone(bool b)
		{
			m_mapModderWorkDone = b;
		}

		void getQuadrantBufferForCache(TheWorld_Utils::MemoryBuffer& buffer);
		void getQuadrantBufferForCache(std::string& buffer);
		bool saveQuadrantToDiskCache2(std::string& buffer, std::string& writtenMeshId, bool needUploadToserver = true, bool newMeshId = false, bool lock = false);
		bool saveQuadrantToDiskCache2(TheWorld_Utils::MemoryBuffer& buffer, std::string& writtenMeshId, bool needUploadToserver = true, bool newMeshId = false, bool lock = false);
		bool saveQuadrantToDiskCache2(std::string& writtenMeshId, bool newMeshId = false, bool lock = false);

		void renderGlobalMap(bool b)
		{
			if (m_renderGlobalMap != b)
			{
				m_renderGlobalMap = b;
				renderGlobalMapChanged(true);
			}
		}
		[[nodiscard]] bool renderGlobalMap() const
		{
			return m_renderGlobalMap;
		}
		bool canCacheHeightBuffers(bool b)
		{
			if (m_canCacheHeightBuffers != b)
			{
				m_canCacheHeightBuffers = b;
				return true;
			}
			else
				return false;
		}
		[[nodiscard]] bool canCacheHeightBuffers() const
		{
			return m_canCacheHeightBuffers;
		}
		void renderGlobalMapChanged(bool b);
		[[nodiscard]] bool renderGlobalMapChanged() const
		{
			return m_renderGlobalMapChanged;
		}

		void optimizationLevel(size_t level);
		[[nodiscard]] size_t optimizationLevel() const
		{
			return m_optimizationLevel;
		}
		void optimizationLevelChanged(bool b);
		[[nodiscard]] bool optimizationLevelChanged() const
		{
			return m_optimizationLevelChanged;
		}

		godot::Vector3 getCenter() const
		{
			return m_quadrantCenter;
		}

		[[nodiscard]] bool canHaveHiResCollisionInfo() const;

		[[nodiscard]] bool executingProcess() const
		{
			return m_executingProcess;
		}
		void executingProcess(bool b)
		{
			m_executingProcess = b;
		}

		[[nodiscard]] bool terrainDataJustLoaded() const
		{
			return m_terrainDataJustLoaded;
		}
		void terrainDataJustLoaded(bool b)
		{
			m_terrainDataJustLoaded = b;
		}
		
		godot::Vector4 northQuadrantTextureLayersFromTerrainData();
		godot::Vector4 westQuadrantTextureLayersFromTerrainData();
		godot::Vector4 northwestQuadrantTextureLayersFromTerrainData();
		void getInternalHeightmapBorderRow(std::chrono::system_clock::time_point& lastBorderRefreshTs, TheWorld_Utils::MemoryBuffer& heightmapBorderRow, TheWorld_Utils::QuadrantPos::DirectionSlot requiredBorderDir);
		void getHeightmapCorner(std::chrono::system_clock::time_point& lastBorderRefreshTs, float& heightmapCorner, TheWorld_Utils::QuadrantPos::DirectionSlot requiredBorderDir) const;
		godot::Vector4 quadrantTextureLayers() const;
		NeighbourQuadrantData& northQuadrantData()
		{
			return m_northQuadrantData;
		}
		NeighbourQuadrantData& southQuadrantData()
		{
			return m_southQuadrantData;
		}
		NeighbourQuadrantData& westQuadrantData()
		{
			return m_westQuadrantData;
		}
		NeighbourQuadrantData& eastQuadrantData()
		{
			return m_eastQuadrantData;
		}
		NeighbourQuadrantData& northWestQuadrantData()
		{
			return m_northWestQuadrantData;
		}
		NeighbourQuadrantData& northEastQuadrantData()
		{
			return m_northEastQuadrantData;
		}
		NeighbourQuadrantData& southWestQuadrantData()
		{
			return m_southWestQuadrantData;
		}
		NeighbourQuadrantData& southEastQuadrantData()
		{
			return m_southEastQuadrantData;
		}

		//godot::Ref<godot::Image> getMapImage(void) const
		//{
		//	return m_mapImage;
		//}

		//bool checkBlendNeeded(void);
		bool checkBlendNeeded(bool& heavyCheckBlendExecuted, bool& northSideBlendNeeded, bool& southSideBlendNeeded, bool& eastSideBlendNeeded, bool& westSideBlendNeeded, QuadTree* northQuadrantTree = nullptr, QuadTree* southQuadrantTree = nullptr, QuadTree* eastQuadrantTree = nullptr, QuadTree* westQuadrantTree = nullptr);
		bool checkNorthSideBlendNeeded(bool& heavyCheckBlendExecuted, QuadTree* northQuadrantTree = nullptr, bool fullCheckBlend = true);
		bool checkSouthSideBlendNeeded(bool& heavyCheckBlendExecuted, QuadTree* southQuadrantTree = nullptr, bool fullCheckBlend = true);
		bool checkEastSideBlendNeeded(bool& heavyCheckBlendExecuted, QuadTree* eastQuadrantTree = nullptr, bool fullCheckBlend = true);
		bool checkWestSideBlendNeeded(bool& heavyCheckBlendExecuted, QuadTree* westQuadrantTree = nullptr, bool fullCheckBlend = true);

		void setBlendNeeded(bool b, bool northSideBlendNeeded, bool southSideBlendNeeded, bool eastSideBlendNeeded, bool westSideBlendNeeded);
		[[nodiscard]] bool quadrantBlendNeeded() const
		{
			return m_quadrantBlendNeeded;
		}
		void quadrantBlendNeeded(bool b)
		{
			m_quadrantBlendNeeded = b;
		}
		[[nodiscard]] bool northSideBlendNeeded() const
		{
			return m_northSideBlendNeeded;
		}
		[[nodiscard]] bool southSideBlendNeeded() const
		{
			return m_southSideBlendNeeded;
		}
		[[nodiscard]] bool eastSideBlendNeeded() const
		{
			return m_eastSideBlendNeeded;
		}
		[[nodiscard]] bool westSideBlendNeeded() const
		{
			return m_westSideBlendNeeded;
		}
		[[nodiscard]] bool northQuadrantValid() const
		{
			return m_northQuadrantValid;
		}
		[[nodiscard]] bool southQuadrantValid() const
		{
			return m_southQuadrantValid;
		}
		[[nodiscard]] bool eastQuadrantValid() const
		{
			return m_eastQuadrantValid;
		}
		[[nodiscard]] bool westQuadrantValid() const
		{
			return m_westQuadrantValid;
		}
		bool northSideBlendChecked(bool& checkBlendResult) const
		{
			checkBlendResult = m_northSideBlendCheckResult;
			return m_northSideBlendChecked;
		}
		void northSideBlendChecked(bool b, bool checkBlendResult)
		{
			m_northSideBlendChecked = b;
			m_northSideBlendCheckResult = checkBlendResult;
		}
		bool southSideBlendChecked(bool& checkBlendResult) const
		{
			checkBlendResult = m_southSideBlendCheckResult;
			return m_southSideBlendChecked;
		}
		void southSideBlendChecked(bool b, bool checkBlendResult)
		{
			m_southSideBlendChecked = b;
			m_southSideBlendCheckResult = checkBlendResult;
		}
		bool eastSideBlendChecked(bool& checkBlendResult) const
		{
			checkBlendResult = m_eastSideBlendCheckResult;
			return m_eastSideBlendChecked;
		}
		void eastSideBlendChecked(bool b, bool checkBlendResult)
		{
			m_eastSideBlendChecked = b;
			m_eastSideBlendCheckResult = checkBlendResult;
		}
		bool westSideBlendChecked(bool& checkBlendResult) const
		{
			checkBlendResult = m_westSideBlendCheckResult;
			return m_westSideBlendChecked;
		}
		void westSideBlendChecked(bool b, bool checkBlendResult)
		{
			m_westSideBlendChecked = b;
			m_westSideBlendCheckResult = checkBlendResult;
		}
		void resetCheckBlendStatus()
		{
			m_northSideBlendChecked = false;
			m_southSideBlendChecked = false;
			m_eastSideBlendChecked = false;
			m_westSideBlendChecked = false;
			m_northSideBlendCheckResult = false;
			m_southSideBlendCheckResult = false;
			m_eastSideBlendCheckResult = false;
			m_westSideBlendCheckResult = false;
		}
		void prepareToCheckBlendNeeded();
		[[nodiscard]] QuadTree* getQuadTree() const
		{
			return m_quadTree;
		}

		[[nodiscard]] std::string textureLayout() const
		{
			return m_textureLayout;
		}
		[[nodiscard]] std::string continentName() const
		{
			return m_continentName;
		}

		void updateTerrainEditTextureLayers();

		//godot::Ref<godot::ImageTexture> getHeightmapBorderRowsTexture(void)
		//{
		//	return m_heightmapBorderRowsTexture;
		//}

		//void setHeightmapBorderRowsTexture(godot::Ref<godot::ImageTexture> texture)
		//{
		//	m_heightmapBorderRowsTexture = texture;
		//}

		enum class QuadrantTypeInGrid
		{
			NotSet = -1
			, Inner = 0
			, TopLeftCorner = 1
			, BottomLeftCorner = 2
			, TopRightCorner = 3
			, BottomRightCorner = 4
			, TopEdge = 5
			, BottomEdge = 6
			, LeftEdge = 7
			, RightEdge = 8
		};
		godot::Vector2i quadrantPosInGrid(QuadrantTypeInGrid& type) const;

		void populateHeightmap(TheWorld_Utils::HeightMap& heightMap);

	private:
		TheWorld_Utils::MeshCacheBuffer& getInternalMeshCacheBuffer();
		void loadTerrainDataFromCache();

	private:
		TheWorld_Utils::QuadrantPos m_quadrantPos;
		GDN_TheWorld_Viewer* m_viewer;
		QuadTree* m_quadTree;
		static const std::string c_defaultTextureLayout;
		static const std::string c_defaultContinentName;
		std::string m_textureLayout = c_defaultTextureLayout;
		std::string m_continentName = c_defaultContinentName;
		bool m_lockInternalDataUntilCompleteProcessExecution = false;
		TheWorld_Utils::MeshCacheBuffer m_cache;
		godot::AABB m_globalCoordAABB;
		std::unique_ptr<Collider> m_collider;
		std::unique_ptr<ShaderTerrainData> m_shaderTerrainData;
		bool m_needUploadToServer;
		bool m_internalDataLocked;
		size_t m_internalDataLockingCount = 0;
		std::thread::id m_internalDataLockingTid = std::thread::id();
		std::recursive_mutex m_mtxInternalData;
		//bool m_empty = true;

		GDN_TheWorld_MapModder* m_mapModder = nullptr;
		bool m_mapModderWorkDone = false;

		godot::Vector3 m_quadrantCenter;

		// Terrain Values
		std::string m_meshId;
		//TheWorld_Utils::MemoryBuffer m_float16HeightsBuffer;	// each height is expressed as a 16-bit float (image with FORMAT_RH) and are serialized line by line (each line from x=0 to x=numVertexPerQuadrant, first line ==> z=0, last line z=numVertexPerQuadrant)
		TheWorld_Utils::MemoryBuffer m_float32HeightsBuffer;	// each height is expressed as a 32-bit and are serialized as above
		//TheWorld_Utils::MemoryBuffer m_normalsBuffer;			// each normal is expressed as a three bytes color (r=normal x, g=normal z, b=normal y) and are serialized in the same order as heights
		//TheWorld_Utils::MemoryBuffer m_splatmapBuffer;			// for each vertex there is a four bytes color (r=lowElevationTex %, g=dirtTex %, b=highElevationTex %, a=slope %) and are serialized in the same order as heights
		//TheWorld_Utils::MemoryBuffer m_colormapBuffer;			// Vertices color
		TheWorld_Utils::MemoryBuffer m_globalmapBuffer;
		TheWorld_Utils::NamedDataBuffer m_namedDataBuffer;
		std::unique_ptr<TheWorld_Utils::TerrainEdit> m_terrainEdit;

		static TheWorld_Utils::MemoryBuffer s_emptyHeightmapBorderQuadrantRows;
		static std::recursive_mutex s_emptyHeightmapBorderQuadrantRowsMtx;

		//godot::Ref<godot::ImageTexture> m_heightmapBorderRowsTexture;
		// Internal border rows of my own heights (m_float16HeightsBuffer), used to build neighbours shader heightmaps with a border of heights on each side: internal means that it is not the border of the quadrant but the line
		// internally adjacent to that to build an extended heightmap in neighbours quadrants
		TheWorld_Utils::MemoryBuffer m_heightmapInternalNorthBorderRow;		// internal north border row of my own heights (m_float32HeightsBuffer), used to build neighbours shader heightmaps with a border of heights on each side
		TheWorld_Utils::MemoryBuffer m_heightmapInternalSouthBorderRow;		// internal south border row of my own heights (m_float32HeightsBuffer), used to build neighbours shader heightmaps with a border of heights on each side
		TheWorld_Utils::MemoryBuffer m_heightmapInternalWestBorderRow;		// internal west border row of my own heights (m_float32HeightsBuffer), used to build neighbours shader heightmaps with a border of heights on each side
		TheWorld_Utils::MemoryBuffer m_heightmapInternalEastBorderRow;		// internal east border row of my own heights (m_float32HeightsBuffer), used to build neighbours shader heightmaps with a border of heights on each side
		std::chrono::system_clock::time_point m_lastHeightmapBordersRefreshTs = TheWorld_Utils::null_time_point();

		//TheWorld_Utils::MemoryBuffer m_splatmapNorthBorderRow;		// north border row of the splatmap
		//TheWorld_Utils::MemoryBuffer m_splatmapSouthBorderRow;		// south border row of the splatmap
		//TheWorld_Utils::MemoryBuffer m_splatmapWestBorderRow;		// west border row of the splatmap
		//TheWorld_Utils::MemoryBuffer m_splatmapEastBorderRow;		// east border row of the splatmap
		//std::chrono::system_clock::time_point m_lastSplatmapBordersRefreshTs;

#ifdef REAL_T_IS_DOUBLE
		godot::PackedFloat64Array m_heightsForCollider;
#else
		godot::PackedFloat32Array m_heightsForCollider;
#endif // REAL_T_IS_DOUBLE
		//godot::Ref<godot::Image> m_mapImage;
		// Terrain Values

		NeighbourQuadrantData m_northQuadrantData;
		NeighbourQuadrantData m_southQuadrantData;
		NeighbourQuadrantData m_westQuadrantData;
		NeighbourQuadrantData m_eastQuadrantData;

		NeighbourQuadrantData m_northWestQuadrantData;
		NeighbourQuadrantData m_northEastQuadrantData;
		NeighbourQuadrantData m_southWestQuadrantData;
		NeighbourQuadrantData m_southEastQuadrantData;

		bool m_sendHeightsToShader;
		bool m_sendNormalsToShader;
		bool m_sendSplatmapToShader;
		bool m_sendColorsToShader;
		bool m_sendGlobalmapToShader;
		bool m_texturesUpdated;
		//bool m_terrainValuesCanBeCleared;

		bool m_renderGlobalMap = false;
		bool m_renderGlobalMapChanged = false;
		bool m_canCacheHeightBuffers = false;
		size_t m_optimizationLevel = 0;		// optimization level 0 = no optimization: we use full texture and we can split root chunk in child chunks according to distance from camera, for optimization level > 0 we use compressed textures and we don't split the root chunk
		bool m_optimizationLevelChanged = false;

		bool m_executingProcess = false;
		bool m_terrainDataJustLoaded = false;

		bool m_quadrantBlendNeeded = false;
		bool m_northSideBlendNeeded = false;
		bool m_southSideBlendNeeded = false;
		bool m_eastSideBlendNeeded = false;
		bool m_westSideBlendNeeded = false;
		bool m_northQuadrantValid = false;
		bool m_southQuadrantValid = false;
		bool m_eastQuadrantValid = false;
		bool m_westQuadrantValid = false;
		bool m_northSideBlendChecked = false;
		bool m_southSideBlendChecked = false;
		bool m_eastSideBlendChecked = false;
		bool m_westSideBlendChecked = false;
		bool m_northSideBlendCheckResult = false;
		bool m_southSideBlendCheckResult = false;
		bool m_eastSideBlendCheckResult = false;
		bool m_westSideBlendCheckResult = false;

		TheWorld_Utils::LevelCurvesManager m_levelCurvesManager;
	};

	class ShaderTerrainData
	{
	public:
#define water_globalmap_gdshader_u_sea_color		godot::Color(43.0F / 255.0F, 57.0F / 255.0F, 73.0F / 255.0F)	// 0,16863, 0,22353, 0,28627

// Shader Params
#define SHADER_PARAM_GRID_POS						"u_grid_pos"
#define SHADER_PARAM_OPTLVL_INCREMENT				"u_optlvl_increment"
#define SHADER_PARAM_NUM_QUADRANTS_PER_GRID_SIZE	"u_num_quadrants_per_grid_size"

#define SHADER_PARAM_GRID_CONTROL_1					"u_grid_control_1"
#define SHADER_PARAM_GRID_CONTROL_2					"u_grid_control_2"
#define SHADER_PARAM_GRID_CONTROL_3					"u_grid_control_3"

#define SHADER_PARAM_HEIGHTMAP_OPTLVL_INC_0			"u_heightmap_array_optlvl_inc_0"
#define SHADER_PARAM_HEIGHTMAP_OPTLVL_INC_1			"u_heightmap_array_optlvl_inc_1"
#define SHADER_PARAM_HEIGHTMAP_OPTLVL_INC_2			"u_heightmap_array_optlvl_inc_2"
#define SHADER_PARAM_HEIGHTMAP_OPTLVL_INC_3			"u_heightmap_array_optlvl_inc_3"

#define SHADER_PARAM_TERRAIN_HEIGHTMAP				"u_terrain_heightmap"
#define SHADER_EXTRA_VERTICES_ON_HEIGHTMAP			"u_extra_vertices_on_heightmap"
//#define SHADER_PARAM_TERRAIN_HEIGHTMAP_BORDER_ROWS	"u_terrain_heightmap_border_rows"
//#define SHADER_PARAM_TERRAIN_NORMALMAP				"u_terrain_normalmap"
//#define SHADER_PARAM_TERRAIN_SPLATMAP				"u_terrain_splatmap"
//#define SHADER_PARAM_TERRAIN_COLORMAP				"u_terrain_colormap"
//#define SHADER_PARAM_TERRAIN_GLOBALMAP			"u_terrain_globalmap"

#define SHADER_PARAM_INVERSE_TRANSFORM				"u_terrain_inverse_transform"
//#define SHADER_PARAM_NORMAL_BASIS					"u_terrain_normal_basis"
#define SHADER_PARAM_QUADRANT_SIZE					"u_quadrant_size"
#define SHADER_PARAM_GRID_STEP_OPTLVL_ZERO			"u_grid_step_optlvl_zero"
#define SHADER_PARAM_FORCE_ELEVATION_0				"u_force_height_0"
//#define SHADER_PARAM_USE_GLOBALMAP					"u_use_globalmap"
#define SHADER_PARAM_OPTIMIZATION_LEVEL				"u_optimization_level"


#define SHADER_PARAM_NEED_BLENDING					"u_need_blending"
#define SHADER_PARAM_NEED_BLENDING_NORTH			"u_need_blending_north"
#define SHADER_PARAM_NEED_BLENDING_SOUTH			"u_need_blending_south"
#define SHADER_PARAM_NEED_BLENDING_EAST				"u_need_blending_east"
#define SHADER_PARAM_NEED_BLENDING_WEST				"u_need_blending_west"
#define SHADER_PARAM_WIRE_ALBEDO					"u_wireframe_albedo"
#define SHADER_PARAM_NEED_BLENDING_ALBEDO			"u_need_blending_albedo"
#define SHADER_PARAM_SELECTED_ALBEDO				"u_selected_albedo"

#define GLOBAL_SHADER_PARAM_TIME					"gu_time"
//#define GLOBAL_SHADER_PARAM_GRID_STEP				"gu_grid_step"

#define GLOBAL_SHADER_PARAM_ALBEDO_DISPL_ARRAY		"gu_ground_albedo_displ_array"
#define GLOBAL_SHADER_PARAM_NORMAL_ROUGHNESS_ARRAY	"gu_ground_normal_roughness_array"
#define GLOBAL_SHADER_PARAM_BASE_VALUES_ARRAY		"gu_ground_base_values_array"
//#define GLOBAL_SHADER_PARAM_GROUND_ALBEDO_ARRAY		"gu_ground_albedo_array"
//#define GLOBAL_SHADER_PARAM_GROUND_NORMAL_ARRAY		"gu_ground_normal_array"
//#define GLOBAL_SHADER_PARAM_GROUND_ROUGHNESS_ARRAY	"gu_ground_roughness_array"
//#define GLOBAL_SHADER_PARAM_GROUND_DISPL_ARRAY		"gu_ground_displ_array"
//#define GLOBAL_SHADER_PARAM_GROUND_AO_ARRAY			"gu_ground_ao_array"

#define GLOBAL_SHADER_PARAM_CAM_ALTITUDE			"gu_camera_altitude_from_terrain"
#define SHADER_PARAM_OVERRIDE_CAM_ALTITUDE			"u_override_camera_altitude_from_terrain"
//#define GLOBAL_SHADER_PARAM_CAM_POS					"gu_camera_pos"
//#define GLOBAL_SHADER_PARAM_CAM_ON_SEA			"gu_camera_on_sea"
//#define GLOBAL_SHADER_PARAM_CAM_UNDER_WATER		"gu_camera_under_water"
//#define GLOBAL_SHADER_PARAM_SHOW_SEA				"gu_show_sea"
//#define GLOBAL_SHADER_PARAM_SHOW_TERRAIN			"gu_show_terrain"
#define GLOBAL_SHADER_PARAM_SHOW_CHUNKS				"gu_show_chunks"
#define GLOBAL_SHADER_PARAM_SHOW_WIREFRAME			"gu_show_wireframe"
#define GLOBAL_SHADER_PARAM_SHOW_NEED_BLENDING		"gu_show_need_blending"
//#define GLOBAL_SHADER_PARAM_INVERSE_TRANSFORM		"gu_terrain_inverse_transform"
//#define GLOBAL_SHADER_PARAM_TEXTURE_OVERFLOW_SIZE	"gu_texture_overflow_size"				// actual value must be set in internal member variable GDN_TheWorld_Globals::m_textureBlendingSize to avoid reading it from RenderingServer (slow operation)
//#define GLOBAL_SHADER_PARAM_TEXTURE_BLENDING_SIZE	"gu_splatmap_blending_size"				// actual value must be set in internal member variable GDN_TheWorld_Globals::m_splatmapBlendingSize to avoid reading it from RenderingServer (slow operation)
#define GLOBAL_SHADER_PARAM_FORCE_ELEVATION_0		"gu_force_height_0"
#define GLOBAL_SHADER_PARAM_HIGHLIGHT_HIT_QUAD		"gu_highlight_hit_quadrant"
#define GLOBAL_SHADER_PARAM_HOLD_BLENDING			"gu_hold_blending"

#define GLOBAL_SHADER_PARAM_TERRAIN_QUAD_BORDER_DISTANCE				"gu_terrain_quad_border_distance"

#define GLOBAL_SHADER_PARAM_SEA_FLAT_SEA_HEIGHT							"gu_sea_flat_sea_height"
#define	DEFAULT_SHADER_PARAM_SEA_FLAT_SEA_HEIGHT							THEWORLD_SEA_LEVEL
#define GLOBAL_SHADER_PARAM_SEA_WAVE									"gu_sea_wave"
#define GLOBAL_SHADER_PARAM_WATER_FOAM									"gu_water_foam"
#define GLOBAL_SHADER_PARAM_SEA_TEXTURE_NORMAL							"gu_sea_texture_normal"
#define GLOBAL_SHADER_PARAM_SEA_TEXTURE_NORMAL2							"gu_sea_texture_normal2"
#define GLOBAL_SHADER_PARAM_SEA_NOISE_SCALE								"gu_sea_noise_scale"
#define	DEFAULT_SHADER_PARAM_SEA_NOISE_SCALE								1000.0f
#define GLOBAL_SHADER_PARAM_SEA_TIME_SCALE								"gu_sea_time_scale"
#define	DEFAULT_SHADER_PARAM_SEA_TIME_SCALE									0.0005f
#define GLOBAL_SHADER_PARAM_SEA_ROUGH_FACTOR							"gu_sea_rough_factor"
#define	DEFAULT_SHADER_PARAM_SEA_ROUGH_FACTOR								10.0f
#define GLOBAL_SHADER_PARAM_SEA_HEIGHT_SCALE							"gu_sea_height_scale"
#define	DEFAULT_SHADER_PARAM_SEA_HEIGHT_SCALE								4.0f
#define GLOBAL_SHADER_PARAM_SEA_END_CAM_ALT_FOR_WAVES					"gu_sea_end_camera_altitude_for_waves"
#define	DEFAULT_SHADER_PARAM_SEA_END_CAM_ALT_FOR_WAVES						1000.0f
#define GLOBAL_SHADER_PARAM_SEA_START_CAM_ALT_FOR_WAVES_ATTENUATION		"gu_sea_start_camera_altitude_for_waves_attenuation"
#define	DEFAULT_SHADER_PARAM_SEA_START_CAM_ALT_FOR_WAVES_ATTENUATION		200.0f
#define GLOBAL_SHADER_PARAM_SEA_START_TERR_DEPTH_FOR_WAVES_ATTENUATION	"gu_sea_start_terrain_depth_for_waves_attenuation"
#define	DEFAULT_SHADER_PARAM_SEA_START_TERR_DEPTH_FOR_WAVES_ATTENUATION		50.0f
#define GLOBAL_SHADER_PARAM_SEA_SCALE_OFFSET_THRESHOLD					"gu_sea_scale_offset_threshold"
#define	DEFAULT_SHADER_PARAM_SEA_SCALE_OFFSET_THRESHOLD						20.0f

//#define SHADER_PARAM_HIGH_MOUNTAINS_TEX_INDEX			"u_high_mountains_tex_index"
//#define SHADER_PARAM_HIGH_MOUNTAINS_ALTITUDE_THRESHOLD	"u_high_mountains_alt_threshold"
//#define SHADER_PARAM_MOUNTAINS_TEX_INDEX				"u_mountains_tex_index"
//#define SHADER_PARAM_MOUNTAINS_ALTITUDE_THRESHOLD		"u_mountains_alt_threshold"
//#define SHADER_PARAM_LOW_MOUNTAINS_TEX_INDEX			"u_low_mountains_tex_index"
//#define SHADER_PARAM_LOW_MOUNTAINS_ALTITUDE_THRESHOLD	"u_low_mountains_alt_threshold"
//#define SHADER_PARAM_HILLS_TEX_INDEX					"u_hills_tex_index"
//#define SHADER_PARAM_HILLS_ALTITUDE_THRESHOLD			"u_hills_alt_threshold"
//#define SHADER_PARAM_PLAINS_TEX_INDEX					"u_plains_tex_index"
//#define SHADER_PARAM_PLAINS_ALTITUDE_THRESHOLD			"u_plains_alt_threshold"
//#define SHADER_PARAM_ABYSS_TEX_INDEX					"u_abyss_tex_index"
//#define SHADER_PARAM_DIRT_TEX_INDEX						"u_dirt_tex_index"
//#define SHADER_PARAM_ROCKS_TEX_INDEX					"u_rocks_tex_index"

#define SHADER_PARAM_CAM_ON_SEA						"u_camera_on_sea"
#define SHADER_PARAM_CAM_UNDER_WATER				"u_camera_under_water"

#define SHADER_PARAM_GROUND_LAYERS					"u_ground_layers"	// godot::Plane (vec4) ==> normal_x (vec4 x) = low, normal_y (vec4 y) = high, normal_z (vec4 z) = dirt, d (vec4 w) = rock
#define SHADER_PARAM_NORTH_GROUND_LAYERS			"u_north_ground_layers"
//#define SHADER_PARAM_SOUTH_GROUND_LAYERS			"u_south_ground_layers"
#define SHADER_PARAM_WEST_GROUND_LAYERS				"u_west_ground_layers"
//#define SHADER_PARAM_EAST_GROUND_LAYERS			"u_east_ground_layers"
#define SHADER_PARAM_NORTH_WEST_GROUND_LAYERS		"u_north_west_ground_layers"
//#define SHADER_PARAM_SOUTH_EAST_GROUND_LAYERS		"u_south_east_ground_layers"

//#define SHADER_PARAM_NORTH_WEST_CORNER_SPLATMAP_TEXEL	"u_north_west_corner_splatmap_texel"
//#define SHADER_PARAM_NORTH_BORDER_SPLATMAP			"u_north_border_splatmap"
//#define SHADER_PARAM_WEST_BORDER_SPLATMAP			"u_west_border_splatmap"
#define SHADER_PARAM_TEXTURE_OVERFLOW_SIZE_OVERRIDE	"u_texture_overflow_size_override"

#define SHADER_PARAM_EDITMODE_SELECTED				"u_editmode_selected"
#define SHADER_PARAM_MOUSE_HIT_UV_QUADRANT			"u_mouse_hit_uv_quadrant"
#define SHADER_PARAM_MOUSE_HIT_RADIUS				"u_mouse_hit_radius"
#define SHADER_PARAM_QUAD_BORDER_LINE_THICKNESS		"u_quad_border_line_thickness"

#define SHADER_PARAM_MOUSE_GRID_ON					"u_grid_on"
#define SHADER_PARAM_GENERATE_GLOBAL_MAP			"u_generate_global_map"

#define SHADER_PARAM_VERTICES_PER_CHUNK				"u_num_vertices_per_chunk"
//#define SHADER_PARAM_VERTICES_PER_QUADRANT			"u_num_vertices_per_quadrant"
#define SHADER_PARAM_LOOKDEV_LOD					"u_lod"
#define	SHADER_PARAM_LOD_GRID_STEP					"u_lod_grid_step"
#define	SHADER_PARAM_LOD_CHUNK_SIZE					"u_lod_chunk_size"

//#define SHADER_PARAM_GROUND_ALBEDO_BUMP_0			"u_ground_albedo_bump_0"
//#define SHADER_PARAM_GROUND_ALBEDO_BUMP_1			"u_ground_albedo_bump_1"
//#define SHADER_PARAM_GROUND_ALBEDO_BUMP_2			"u_ground_albedo_bump_2"
//#define SHADER_PARAM_GROUND_ALBEDO_BUMP_3			"u_ground_albedo_bump_3"

//#define SHADER_PARAM_GROUND_NORMAL_ROUGHNESS_0		"u_ground_normal_roughness_0"
//#define SHADER_PARAM_GROUND_NORMAL_ROUGHNESS_1		"u_ground_normal_roughness_1"
//#define SHADER_PARAM_GROUND_NORMAL_ROUGHNESS_2		"u_ground_normal_roughness_2"
//#define SHADER_PARAM_GROUND_NORMAL_ROUGHNESS_3		"u_ground_normal_roughness_3"

#define SHADER_PARAM_GROUND_UV_SCALE_PER_TEXTURE	"u_ground_uv_scale_per_texture"
#define SHADER_PARAM_DEPTH_BLENDING					"u_depth_blending"
#define SHADER_PARAM_TRIPLANAR						"u_triplanar"
#define SHADER_PARAM_TILE_REDUCTION_PER_TEXTURE		"u_tile_reduction_per_texture"
#define SHADER_PARAM_GLOBALMAP_BLEND_START			"u_globalmap_blend_start"
#define SHADER_PARAM_GLOBALMAP_BLEND_DISTANCE		"u_globalmap_blend_distance"
#define SHADER_PARAM_COLORMAP_OPACITY_PER_TEXTURE	"u_colormap_opacity_per_texture"

#define SHADER_PARAM_LOOKDEV_MAP					"u_map"

#define SHADER_PARAM_SLOPE_VERTICAL_FACTOR			"u_slope_vertical_factor"
#define SHADER_PARAM_SLOPE_FLAT_FACTOR				"u_slope_flat_factor"
#define SHADER_PARAM_DIRT_ON_ROCKS_FACTOR			"u_dirt_on_rocks_factor"
#define SHADER_PARAM_HIGH_ELEVATION_FACTOR			"u_high_elevation_factor"
#define SHADER_PARAM_LOW_ELEVATION_FACTOR			"u_low_elevation_factor"
#define SHADER_PARAM_MAX_HEIGHT						"u_max_height"
#define SHADER_PARAM_MIN_HEIGHT						"u_min_height"
#define SHADER_PARAM_NORTH_HEIGHTS					"u_north_heights"
#define SHADER_PARAM_SOUTH_HEIGHTS					"u_south_heights"
#define SHADER_PARAM_WEST_HEIGHTS					"u_west_heights"
#define SHADER_PARAM_EAST_HEIGHTS					"u_east_heights"

#define SHADER_PARAM_SPLAT_SLOPE_VERTICAL_FACTOR	"u_splat_slope_vertical_factor"
#define SHADER_PARAM_SPLAT_SLOPE_FLAT_FACTOR		"u_splat_slope_flat_factor"
#define SHADER_PARAM_SPLAT_DIRT_ON_ROCKS_FACTOR		"u_splat_dirt_on_rocks_factor"
#define SHADER_PARAM_SPLAT_HIGH_ELEVATION_FACTOR	"u_splat_high_elevation_factor"
#define SHADER_PARAM_SPLAT_LOW_ELEVATION_FACTOR		"u_splat_low_elevation_factor"
#define SHADER_PARAM_SPLAT_MIN_HEIGHT				"u_splat_min_height"
#define SHADER_PARAM_SPLAT_MAX_HEIGHT				"u_splat_max_height"

#define SHADER_PARAM_SHOW_WIREFRAME					"u_show_wireframe"


	public:
		
		class QuadrantControlData
		{
		public:
			QuadrantControlData(const size_t numOptLvlIncrements, int32_t lowElevationTexIdx_r, int32_t highElevationTexIdx_g, int32_t dirtTexIdx_b, int32_t rocksTexIdx_a,
				float highElevationFactor, float lowElevationFactor, float minHeight, float maxHeight, float slopeVerticalFactor, float slopeFlatFactor, float dirtOnRocksFactor, int heightmapIndex)
				: m_numOptLvlIncrements(numOptLvlIncrements), m_lowElevationTexIdx_r(lowElevationTexIdx_r), m_highElevationTexIdx_g(highElevationTexIdx_g), m_dirtTexIdx_b(dirtTexIdx_b), m_rocksTexIdx_a(rocksTexIdx_a),
				m_highElevationFactor(highElevationFactor), m_lowElevationFactor(lowElevationFactor), m_minHeight(minHeight), m_maxHeight(maxHeight),
				m_slopeVerticalFactor(slopeVerticalFactor), m_slopeFlatFactor(slopeFlatFactor), m_dirtOnRocksFactor(dirtOnRocksFactor), m_heightmapIndex(heightmapIndex)
			{
			}

			godot::Color gridControl1Value() const
			{
				uint32_t _numOptLvlIncrements = (m_numOptLvlIncrements & 0x03) << 30;		// bits 30-31	(0-index)
				uint32_t _lowElevationTexIdx_r = (m_lowElevationTexIdx_r & 0x3F) << 24;		// bits 24-29	(0-index)
				uint32_t _highElevationTexIdx_g = (m_highElevationTexIdx_g & 0x3F) << 18;	// bits 18-23	(0-index)
				uint32_t _dirtTexIdx_b = (m_dirtTexIdx_b & 0x3F) << 12;						// bits 12-17	(0-index)
				uint32_t _rocksTexIdx_a = (m_rocksTexIdx_a & 0x3F) << 6;					// bits 6-11	(0-index)

				union
				{
					float f;
					uint32_t u;
				} _gridControl1Value;
				_gridControl1Value.u = _numOptLvlIncrements | _lowElevationTexIdx_r | _highElevationTexIdx_g | _dirtTexIdx_b | _rocksTexIdx_a;
				return godot::Color(_gridControl1Value.f, 0, 0, 0);
			}
			godot::Color gridControl2Value() const
			{
				godot::Color gridControl2Value(m_highElevationFactor, m_lowElevationFactor, m_minHeight, m_maxHeight);
				return gridControl2Value;
			}
			godot::Color gridControl3Value() const
			{
				union
				{
					float f;
					uint32_t u;
				} _heightmapIndex;
				_heightmapIndex.u = m_heightmapIndex & 0x03FF;					// bits 0-9
				godot::Color gridControl3Value(m_slopeVerticalFactor, m_slopeFlatFactor, m_dirtOnRocksFactor, _heightmapIndex.f);
				return gridControl3Value;
			}

		private:
			// u_quadrant_control_1
			size_t m_numOptLvlIncrements = 0;
			int32_t m_lowElevationTexIdx_r = -1;
			int32_t m_highElevationTexIdx_g = -1;
			int32_t m_dirtTexIdx_b = -1;
			int32_t m_rocksTexIdx_a = -1;

			// u_quadrant_control_2
			float m_highElevationFactor = 0;
			float m_lowElevationFactor = 0;
			float m_minHeight = 0;
			float m_maxHeight = 0;

			// u_quadrant_control_3
			float m_slopeVerticalFactor = 0;
			float m_slopeFlatFactor = 0;
			float m_dirtOnRocksFactor = 0;
			int m_heightmapIndex = -1;
		};

		class GridControlData
		{
		public:
			GridControlData()
			{
				m_gridControl1Image = godot::Image::create_empty(static_cast<int32_t>(1), static_cast<int32_t>(1), false, godot::Image::Format::FORMAT_RF);
				m_gridControl2Image = godot::Image::create_empty(static_cast<int32_t>(1), static_cast<int32_t>(1), false, godot::Image::Format::FORMAT_RGBAF);
				m_gridControl3Image = godot::Image::create_empty(static_cast<int32_t>(1), static_cast<int32_t>(1), false, godot::Image::Format::FORMAT_RGBAF);

				m_gridControl1Texture = godot::ImageTexture::create_from_image(m_gridControl1Image);
				m_gridControl2Texture = godot::ImageTexture::create_from_image(m_gridControl2Image);
				m_gridControl3Texture = godot::ImageTexture::create_from_image(m_gridControl3Image);

				//godot::RenderingServer* RS = godot::RenderingServer::get_singleton();
				//m_gridControl1TexRID = RS->create_texture();
			}
			
			//void setData(GDN_TheWorld_Viewer* viewer, godot::Vector2 gridPos, WorldQuadrantsMap& worldQuadrantMap, size_t numQuadrantsPerGridSize, std::vector<QuadTree*>& quadrantsToRefresh);

			godot::Ref<godot::Texture2D> getGridControl1Tex()
			{
				//godot::Ref<godot::Texture2D> tex;
				//tex = godot::ImageTexture::create_from_image(m_gridControl1Image);
				//my_assert(tex != nullptr);
				//return tex;
				if (m_gridControl1Texture->get_width() != m_gridControl1Image->get_width())
				{
					m_gridControl1Texture->set_image(m_gridControl1Image);
				}
				else
				{
					m_gridControl1Texture->update(m_gridControl1Image);
				}
				return m_gridControl1Texture;
			}
			godot::Ref<godot::Texture2D> getGridControl2Tex()
			{
				//godot::Ref<godot::Texture2D> tex;
				//tex = godot::ImageTexture::create_from_image(m_gridControl2Image);
				//my_assert(tex != nullptr);
				//return tex;
				if (m_gridControl2Texture->get_width() != m_gridControl2Image->get_width())
				{
					m_gridControl2Texture->set_image(m_gridControl2Image);
				}
				else
				{
					m_gridControl2Texture->update(m_gridControl2Image);
				}
				return m_gridControl2Texture;
			}
			godot::Ref<godot::Texture2D> getGridControl3Tex()
			{
				//godot::Ref<godot::Texture2D> tex;
				//tex = godot::ImageTexture::create_from_image(m_gridControl3Image);
				//my_assert(tex != nullptr);
				//return tex;
				if (m_gridControl3Texture->get_width() != m_gridControl3Image->get_width())
				{
					m_gridControl3Texture->set_image(m_gridControl3Image);
				}
				else
				{
					m_gridControl3Texture->update(m_gridControl3Image);
				}
				return m_gridControl3Texture;

			}

			[[nodiscard]] godot::Ref<godot::Texture2DArray> getHeightmapTexArrayOptlvlInc(size_t optLvlInc) const
			{
				my_assert(optLvlInc >= 0 and optLvlInc < MAX_OPTLVL_INCREMENTS_TO_SHADER);
				godot::Ref<godot::Texture2DArray> _heightmapArrayOptimizationlevelInc = memnew(godot::Texture2DArray);
				godot::Error e = godot::Error::OK;
				if (m_heightmapArrayOptLvlIncrements[optLvlInc].size() > 0)
				{
					e = _heightmapArrayOptimizationlevelInc->create_from_images(m_heightmapArrayOptLvlIncrements[optLvlInc]);
				}
				my_assert(e == godot::Error::OK);
				return _heightmapArrayOptimizationlevelInc;
			}

			void releaseData()
			{
				//m_gridControl1Image.unref();
				//m_gridControl2Image.unref();
				//m_gridControl3Image.unref();
				for (int i = 0; i < MAX_OPTLVL_INCREMENTS_TO_SHADER; i++)
				{
					m_heightmapArrayOptLvlIncrements[i].clear();
				}
			}

		private:
			GDN_TheWorld_Viewer* m_viewer = nullptr;

			godot::Ref<godot::Image> m_gridControl1Image;
			godot::Ref<godot::Image> m_gridControl2Image;
			godot::Ref<godot::Image> m_gridControl3Image;
			godot::Ref<godot::ImageTexture> m_gridControl1Texture;
			godot::Ref<godot::ImageTexture> m_gridControl2Texture;
			godot::Ref<godot::ImageTexture> m_gridControl3Texture;

			godot::TypedArray<godot::Image> m_heightmapArrayOptLvlIncrements[MAX_OPTLVL_INCREMENTS_TO_SHADER];
		};

		enum class LookDev {
			NotSet = 0
			, Heights = 1
			, Normals = 2
			, Splat = 3
			, Color = 4
			, Global = 5
			, ChunkLod = 6
			, Universe = 7
			, ShaderArt = 8
			, Lightning = 9
			, StarNest = 10
			, FlaringStar = 11
			, AnimatedDiamond = 12
			, PlasmaWaves = 13
		};

		ShaderTerrainData(GDN_TheWorld_Viewer* viewer, QuadTree* quadTree);
		~ShaderTerrainData();

		[[nodiscard]] GDN_TheWorld_Viewer* Viewer() const
		{
			return m_viewer;
		}

		void init();
		//static godot::Ref<godot::Image> readGroundTexture(godot::String fileName, bool& ok, GDN_TheWorld_Viewer* viewer = nullptr);
		//static void getGroundTexture(godot::String fileName, GroundTexture* groundTexture, GDN_TheWorld_Viewer* viewer = nullptr);
		[[nodiscard]] bool materialParamsNeedReset() const
		{
			return m_materialParamsNeedReset;
		}
		void materialParamsNeedReset(bool b);
		void resetMaterialParams(enum QuadType type, bool& lastProcessExecutionInterrupted /*, LookDev lookdev*/);
		[[nodiscard]] bool materialParamsNeedUpdateTransformChanged() const
		{
			return m_materialParamsNeedUpdateTransformChanged;
		}
		[[nodiscard]] bool materialParamsNeedUpdate() const
		{
			return m_materialParamsNeedUpdate;
		}
		void materialParamsNeedUpdate(bool b, bool transformChanged = false);
		void updateMaterialParams(enum QuadType type, /*LookDev lookdev,*/ bool updateTerrainData = true, bool freeMaps = true);
		enum class ImageType
		{
			heightmap = 0
			,normalmap = 1
			,splatmap = 2
			,globalmap = 3
			,colormap = 4
		};
		void cacheTerrainDataForShader(std::string profileHeader, enum ImageType imageType);
		godot::Ref<godot::Image> getImageAtResolution(std::string& profileHeader, godot::Ref<godot::Image> hiResImage, std::map<size_t, godot::Ref<godot::Image>>& resizedImageMap, size_t optimizationLevel, size_t resolution) const;
		godot::Ref<godot::Image> getImageAtResolution(std::string& profileHeader, enum ImageType imageType, size_t optimizationLevel, size_t resolution);
		godot::Ref<godot::Image> getImageAtOptimizationLevel(std::string& profileHeader, enum ImageType imageType, size_t optimizationLevel);
		godot::Ref<godot::Image> resizeImage(std::string& profileHeader, godot::Ref<godot::Image> hiResImage, size_t newResolution, std::map<size_t, godot::Ref<godot::Image>>& resizedImageMap, size_t optimizationLevel) const;
		godot::Ref<godot::Material> getRegularSeaMaterial(bool reload = false);
		godot::Ref<godot::Material> getGlobalmapSeaMaterial(bool reload = false);
		godot::Ref<godot::Material> getRegularTerrainMaterial(bool reload = false);
		void releaseRegularTerrainMaterial();
		godot::Ref<godot::Material> getLookDevMaterial(enum ShaderTerrainData::LookDev lookDev, bool reload = false);
		void releaseLookDevMaterial();
		std::map<int, godot::Ref<godot::ShaderMaterial>>& getLookDevChunkLodMaterials();
		void releaseLookDevChunkLodMaterials();
		godot::Ref<godot::Material> getLookDevChunkLodMaterial(int lod, bool reload = false);
		static void freeLookDevSubViewport();
		static void releaseGlobals();
		static std::string getGroundTexturesDir();
		static godot::Ref<godot::Image> loadGroundImage(std::string filePath, std::string mapType, std::string groundImageName, int desiredImageSize, int desiredImageFormat, bool returnEmpty, GDN_TheWorld_Viewer* viewer = nullptr);
		static godot::Ref<godot::Texture2D> loadGroundTexture(std::string filePath, std::string mapType, std::string groundImageName, int desiredImageSize, int desiredImageFormat, bool returnEmpty, GDN_TheWorld_Viewer* viewer = nullptr);
		static void loadAllGroundTextures(std::string groundTexturesDir, GDN_TheWorld_Viewer* viewer);
		static bool loadGroundImagesByName(std::string imagesDirPath, std::string imagesDirName, std::string textureName, GDN_TheWorld_Viewer* viewer, godot::Ref<godot::Image>& albedoDisplImage, godot::Ref<godot::Image>& normalRoughnessImage, godot::Ref<godot::Texture2D>& texturePreview);
		class GroundTexture
		{
		public:
			GroundTexture(int32_t idx, std::string layout, std::string textureName, godot::Ref<godot::Texture2D> texturePreview)
			{
				m_idx = idx;
				m_layout = layout;
				m_textureName = textureName;
				m_texturePreview = texturePreview;
			}
			[[nodiscard]] int32_t idx() const
			{
				return m_idx;
			}
			[[nodiscard]] godot::Ref<godot::Texture2D> texturePreview() const
			{
				return m_texturePreview;
			}
			[[nodiscard]] std::string layout() const
			{
				return m_layout;
			}
			[[nodiscard]] std::string textureName() const
			{
				return m_textureName;
			}
			[[nodiscard]] bool isDefaultLayout() const
			{
				if (m_layout.empty() or m_layout == Quadrant::c_defaultTextureLayout)
					return true;
				else
					return false;
			}

		private:
			int32_t m_idx;
			std::string m_layout;
			std::string m_textureName;
			godot::Ref<godot::Texture2D> m_texturePreview;
		};
		class GroundTextures : public std::map<std::string, std::unique_ptr<GroundTexture>>
		{
		public:
			godot::Ref<godot::Texture2D> getTexturePreview(std::string layout, std::string textureName, std::string& textureLayout)
			{
				GroundTexture* g = getGroundTexture(layout, textureName, textureLayout);
				if (g == nullptr)
					return nullptr;
				return g->texturePreview();
			}
			int32_t getTextureIdx(std::string layout, std::string textureName, std::string& layoutForFoundTexture)
			{
				GroundTexture* g = getGroundTexture(layout, textureName, layoutForFoundTexture);
				if (g == nullptr)
					return -1;
				return g->idx();
			}
			[[nodiscard]] std::string getTextureName(int32_t idx) const
			{
				std::string layout;
				return getTextureName(idx, layout);
			}
			std::string getTextureName(int32_t idx, std::string& layout) const
			{
				layout.clear();
				std::string textureName;
				for (auto& groundTexture : *this)
				{
					if (groundTexture.second->idx() == idx)
					{
						textureName = groundTexture.second->textureName();
						layout = groundTexture.second->layout();
						break;
					}
				}
				return textureName;
			}
			bool containTexture(std::string layout, std::string textureName)
			{
				std::string textureLayout;
				GroundTexture* g = getGroundTexture(layout, textureName, textureLayout);
				if (g == nullptr)
					return false;
				else
					return true;;
			}

		private:
			GroundTexture* getGroundTexture(std::string layout, std::string textureName, std::string& layoutForFoundTexture)
			{
				GroundTexture* g = nullptr;
				layoutForFoundTexture = "";
				if (contains(layout + "_" + textureName))
				{
					g = (*this)[layout + "_" + textureName].get();
					layoutForFoundTexture = layout;
				}
				else if (contains(Quadrant::c_defaultTextureLayout + "_" + textureName))
				{
					g = (*this)[Quadrant::c_defaultTextureLayout + "_" + textureName].get();
					layoutForFoundTexture = Quadrant::c_defaultTextureLayout;
				}
				return g;
			}
		};
		static GroundTextures& getGroundTextures()
		{
			return s_groundTextures;
		}

		void mouseHitChanged(godot::Vector2 mouseHit);

		[[nodiscard]] godot::Ref<godot::Image> addExtraBordersToHeightmap(godot::Ref<godot::Image> heightmap, size_t optimizationLevel) const;
		
		godot::Ref<godot::Image> getOrCreateHeightmapImage();
		static godot::Ref<godot::Image> createHeightmapImage(TheWorld_Utils::MemoryBuffer& heightmapBuffer, int _resolution, Quadrant* quadrant);
		//godot::Ref<godot::Image> getOrCreateNormalmapImage();
		//static godot::Ref<godot::Image> createNormalmapImage(TheWorld_Utils::MemoryBuffer& normalmapBuffer, int _resolution);
		//godot::Ref<godot::Image> getOrCreateSplatmapImage();
		//static godot::Ref<godot::Image> createSplatlmapImage(TheWorld_Utils::MemoryBuffer& splatmapBuffer, int _resolution);
		godot::Ref<godot::Image> getOrCreateGlobalmapImage();
		static godot::Ref<godot::Image> createGlobalmapImage(TheWorld_Utils::MemoryBuffer& globalmapBuffer, int _resolution);
		//godot::Ref<godot::Image> getOrCreateColormapImage();
		//static godot::Ref<godot::Image> createColormapImage(TheWorld_Utils::MemoryBuffer& colormapBuffer, int _resolution);

		//godot::Ref<godot::Image> getHiresHeightmapImage(void)
		//{
		//	return m_hiresHeightmapImage;
		//}

		godot::Ref<godot::Image>& getHiresHeightmapImageRef()
		{
			return m_hiresHeightmapImage;
		}
		std::map<size_t, godot::Ref<godot::Image>>& getResizedHeightmapImageMap()
		{
			return m_resizedHeightmapImageMap;
		}
		godot::Ref<godot::Image>& getHiresNormalmapImageRef()
		{
			return m_hiresNormalmapImage;
		}
		std::map<size_t, godot::Ref<godot::Image>>& getResizedNormalmapImageMap()
		{
			return m_resizedNormalmapImageMap;
		}
		godot::Ref<godot::Image>& getHiresSplatmapImageRef()
		{
			return m_hiresSplatmapImage;
		}
		std::map<size_t, godot::Ref<godot::Image>>& getResizedSplatmapImageMap()
		{
			return m_resizedSplatmapImageMap;
		}
		godot::Ref<godot::Image>& getHiresColormapImageRef()
		{
			return m_hiresColormapImage;
		}
		std::map<size_t, godot::Ref<godot::Image>>& getResizedColormapImageMap()
		{
			return m_resizedColormapImageMap;
		}
		godot::Ref<godot::Image>& getHiresGlobalmapImageRef()
		{
			return m_hiresGlobalmapImage;
		}
		std::map<size_t, godot::Ref<godot::Image>>& getResizedGlobalmapImageMap()
		{
			return m_resizedGlobalmapImageMap;
		}

		size_t calcTexMemoryOccupation(size_t& resizedTexMemoryOccupation) const
		{
			size_t occupation = m_hiresHeightmapImage == nullptr ? 0 : m_hiresHeightmapImage->get_data().size();
			occupation += m_hiresNormalmapImage == nullptr ? 0 : m_hiresNormalmapImage->get_data().size();
			occupation += m_hiresSplatmapImage == nullptr ? 0 : m_hiresSplatmapImage->get_data().size();
			occupation += m_hiresGlobalmapImage == nullptr ? 0 : m_hiresGlobalmapImage->get_data().size();
			occupation += m_hiresColormapImage == nullptr ? 0 : m_hiresColormapImage->get_data().size();
			resizedTexMemoryOccupation = calcResizedTexMemoryOccupation();
			occupation += resizedTexMemoryOccupation;
			return occupation;
		}

		[[nodiscard]] size_t calcResizedTexMemoryOccupation() const
		{
			size_t occupation = 0;
			for (auto& item : m_resizedHeightmapImageMap)
				if (item.second != nullptr)
					occupation += item.second->get_data().size();
			for (auto& item : m_resizedNormalmapImageMap)
				if (item.second != nullptr)
					occupation += item.second->get_data().size();
			for (auto& item : m_resizedSplatmapImageMap)
				if (item.second != nullptr)
					occupation += item.second->get_data().size();
			for (auto& item : m_resizedGlobalmapImageMap)
				if (item.second != nullptr)
					occupation += item.second->get_data().size();
			for (auto& item : m_resizedColormapImageMap)
				if (item.second != nullptr)
					occupation += item.second->get_data().size();
			return occupation;
		}

		[[nodiscard]] size_t numExtraNeighbourVerticesInHeightmap() const
		{
			return m_numExtraNeighbourVerticesInHeightmap;
		}
		void numExtraNeighbourVerticesInHeightmap(size_t num)
		{
			m_numExtraNeighbourVerticesInHeightmap = num;
		}

		size_t m_numExtraNeighbourVerticesInHeightmap = 0;

		//void clearCachedTexture(void);

		//static std::string layoutFromContinentId(int32_t id);
		static std::string layoutFromQuadrantPos(TheWorld_Utils::QuadrantPos pos, std::string& continentName);
		static std::string layoutFromQuadrantPos(TheWorld_Utils::QuadrantPos pos);

		static bool s_extraNeighbourBorderInHeightmap;

	private:
		//void debugPrintTexture(std::string tex_name, Ref<Texture> tex);
		//Color encodeNormal(Vector3 normal);

	private:
		static std::string s_groundTexturesDir;
		static std::recursive_mutex s_internalMutex;

		GDN_TheWorld_Viewer* m_viewer;
		QuadTree* m_quadTree;

		godot::Ref<godot::ShaderMaterial> m_regularSeaMaterial;
		godot::Ref<godot::ShaderMaterial> m_globalmapSeaMaterial;

		godot::Ref<godot::ShaderMaterial> m_regularTerrainMaterial;
		godot::Ref<godot::ShaderMaterial> m_lookDevMaterial;
		//static godot::SubViewport* g_lookDevSubviewport;
		static GDN_TheWorld_ShaderTexture* g_lookDevShaderTexture;
		std::map<int, godot::Ref<godot::ShaderMaterial>> m_lookDevChunkLodMaterials;
		bool m_materialParamsNeedUpdate;
		bool m_materialParamsNeedUpdateTransformChanged = false;
		bool m_materialParamsNeedReset;

		godot::Ref<godot::Texture> m_heightmapTexture;
		bool m_heightMapTexModified;
		godot::Ref<godot::Image> m_hiresHeightmapImage;								// original high-res image at optimization level 0
		std::map<size_t, godot::Ref<godot::Image>> m_resizedHeightmapImageMap;

		godot::Ref<godot::Texture> m_normalmapTexture;
		bool m_normalMapTexModified;
		godot::Ref<godot::Image> m_hiresNormalmapImage;								// original high-res image at optimization level 0
		std::map<size_t, godot::Ref<godot::Image>> m_resizedNormalmapImageMap;

		godot::Ref<godot::Texture> m_splatmapTexture;
		bool m_splatMapTexModified;
		godot::Ref<godot::Image> m_hiresSplatmapImage;								// original high-res image at optimization level 0
		std::map<size_t, godot::Ref<godot::Image>> m_resizedSplatmapImageMap;

		godot::Ref<godot::Texture> m_colormapTexture;
		bool m_colorMapTexModified;
		godot::Ref<godot::Image> m_hiresColormapImage;								// original high-res image at optimization level 0
		std::map<size_t, godot::Ref<godot::Image>> m_resizedColormapImageMap;

		godot::Ref<godot::Texture> m_globalmapTexture;
		bool m_globalMapTexModified;
		godot::Ref<godot::Image> m_hiresGlobalmapImage;								// original high-res image at optimization level 0	
		std::map<size_t, godot::Ref<godot::Image>> m_resizedGlobalmapImageMap;

		godot::Ref<godot::ImageTexture> m_neighbourHeightmapBorderRows;				// row 0 = north, row 1 = south, row 2 = west, row 3 = east
		
		static std::recursive_mutex s_mtxStaticData;
		static GroundTextures s_groundTextures;

		class Continent
		{
		public:
			class Margin
			{
			public:
				class Delimiter
				{
				public:
					enum class DelimiterType
					{
						NotSet = -1,
						NW = 0,
						SE = 1
					};

				public:
					void setDelimiter(enum DelimiterType delimiterType, int32_t quadrantPosX, int32_t quadrantPosZ)
					{
						m_delimiterType = delimiterType;
						m_quadrantPosX = quadrantPosX;
						m_quadrantPosZ = quadrantPosZ;
					}
					[[nodiscard]] enum DelimiterType delimiterType() const
					{
						return m_delimiterType;
					}
					[[nodiscard]] int32_t quadrantPosX() const
					{
						return m_quadrantPosX;
					}
					[[nodiscard]] int32_t quadrantPosZ() const
					{
						return m_quadrantPosZ;
					}

				private:
					enum DelimiterType m_delimiterType = DelimiterType::NotSet;
					int32_t m_quadrantPosX = 0;
					int32_t m_quadrantPosZ = 0;
				};

			public:
				Margin()
				{
					m_delimiters[Delimiter::DelimiterType::NW] = std::make_unique<Delimiter>();
					m_delimiters[Delimiter::DelimiterType::SE] = std::make_unique<Delimiter>();
				}
				void setDelimiter(enum Delimiter::DelimiterType delimiterType, int32_t quadrantPosX, int32_t quadrantPosZ)
				{
					m_delimiters[delimiterType]->setDelimiter(delimiterType, quadrantPosX, quadrantPosZ);
				}
				Delimiter* getDelimiter(Delimiter::DelimiterType delimiterType)
				{
					if (not m_delimiters.contains(delimiterType) or m_delimiters[delimiterType]->delimiterType() == Delimiter::DelimiterType::NotSet)
						return nullptr;
					return m_delimiters[delimiterType].get();
				}

			private:
				std::map<Delimiter::DelimiterType, std::unique_ptr<Delimiter>> m_delimiters;
			};

		public:
			Continent(int32_t id, std::string name, std::string layout)
			{
				m_id = id;
				m_name = name;
				m_layout = layout;
			}
			[[nodiscard]] std::string name() const
			{
				return m_name;
			}
			std::string layout()
			{
				if (!m_layout.empty())
					return m_layout;
				else
					return Quadrant::c_defaultTextureLayout;
			}
			bool addMargin(std::string marginAsString)
			{
				int32_t NW_quadrantPosX = 0, NW_quadrantPosZ = 0;
				int32_t SE_quadrantPosX = 0, SE_quadrantPosZ = 0;

				std::vector<std::string> v = TheWorld_Utils::Utils::split(marginAsString, ';');
				if (v.size() != 2)
					return false;
				for (int i = 0; i < v.size(); i++)
				{
					std::vector<std::string> v1 = TheWorld_Utils::Utils::split(v[i], ':');
					if (v1.size() != 2)
						return false;
					std::vector<std::string> v2 = TheWorld_Utils::Utils::split(v1[1], ',');
					if (v2.size() != 2)
						return false;
					if (v1[0] == "NW")
					{
						NW_quadrantPosX = std::stoi(v2[0]);
						NW_quadrantPosZ = std::stoi(v2[1]);
					}
					else if (v1[0] == "SE")
					{
						SE_quadrantPosX = std::stoi(v2[0]);
						SE_quadrantPosZ = std::stoi(v2[1]);
					}
					else
						return false;
				}
				
				m_margins.push_back(std::make_unique<Margin>());
				m_margins.back()->setDelimiter(Margin::Delimiter::DelimiterType::NW, NW_quadrantPosX, NW_quadrantPosZ);
				m_margins.back()->setDelimiter(Margin::Delimiter::DelimiterType::SE, SE_quadrantPosX, SE_quadrantPosZ);

				return true;
			}

			[[nodiscard]] Margin* getMargin(size_t idx) const
			{
				if (idx < m_margins.size())
					return m_margins[idx].get();
				else
					return nullptr;
			}

		private:
			int32_t m_id;
			std::string m_name;
			std::string m_layout;
			std::vector<std::unique_ptr<Margin>> m_margins;
		};
		
		static std::map<int32_t, std::unique_ptr<Continent>> s_continents;
	};
	
	class Quad
	{
	public:

		Quad(QuadType chunkType, int slotPosX, int slotPosZ, int lod, enum PosInQuad posInQuad, GDN_TheWorld_Viewer* viewer, QuadTree* quadTree);
		~Quad();

		[[nodiscard]] int slotPosX() const
		{
			return m_slotPosX;
		}
		[[nodiscard]] int slotPosZ() const
		{
			return m_slotPosZ;
		}
		[[nodiscard]] int Lod() const
		{
			return m_lod;
		}
		[[nodiscard]] enum PosInQuad getPosInQuad() const
		{
			return m_posInQuad;
		}

		[[nodiscard]] bool isLeaf() const;
		[[nodiscard]] Quad *getChild(int idx) const;
		void recycleChunk();
		void split();
		void clearChildren();
		void assignChunk();
		[[nodiscard]] bool gotJustSplitted() const
		{
			return m_justSplitted;
		}
		void setJustSplitted(bool b)
		{
			m_justSplitted = b;
		}
		[[nodiscard]] bool gotJustJoined() const
		{
			return m_justJoined;
		}
		void setJustJoined(bool b)
		{
			m_justJoined = b;
		}
		[[nodiscard]] Chunk* getChunk() const
		{
			return m_chunk; 
		}
		AABB getChunkAABB()
		{
			AABB aabb;
			if (m_chunkAABB == aabb)
			{
				if (m_chunk != nullptr)
					m_chunkAABB = m_chunk->getAABB();
				else
					return aabb;
			}
			return m_chunkAABB;
		}
		void resetChachedChunkAABB()
		{
			m_chunkAABB = AABB();
		}
		[[nodiscard]] float getChunkSizeInWUs() const
		{
			return m_chunkSizeInWUs; 
		}
		void setCameraPosInMap(godot::Vector3 cameraPosInMap) const;
		void setSplitRequired(bool b)
		{
			if (b)
				m_splitRequired = b;
			else
				m_splitRequired = b;
		}
		[[nodiscard]] bool splitRequired() const
		{
			return m_splitRequired;
		}


	private:
		enum QuadType m_quadType = QuadType::NotSet;
		enum PosInQuad m_posInQuad;
		std::array<std::unique_ptr<Quad>, 4> m_children;
		Chunk* m_chunk;
		int m_slotPosX;	// expresses the orizzontal (X) and vertical (Z) position of the quad (and of the corrispondig chunk) in the grid of chunks
		int m_slotPosZ;	// at the current (of the quad) lod : 0 the first chunk, 1 the following to the max number of chunks on a size for the specific lod
		int m_lod;
		GDN_TheWorld_Viewer* m_viewer;
		QuadTree* m_quadTree;
		AABB m_chunkAABB;
		float m_chunkSizeInWUs;
		bool m_splitRequired;
		bool m_justSplitted = false;
		bool m_justJoined = false;
	};

	enum class QuadrantStatus
	{
		notSet = -99
		,loadTerrainDataFromCacheNeeded = -4
		,loadTerrainDataFromCacheInProgress = -3
		,refreshTerrainDataNeeded = -2
		,refreshTerrainDataInProgress = -1
		,uninitialized = 0
		,getTerrainDataInProgress = 1
		,initialized = 2
		,toErase = 3
		,initializationStopped = 4
	};

	class QuadTree
	{
	private:
		class Quads
		{
		public:
			Quads()
			{
			}
			~Quads()
			{
			}

		public:
			std::unique_ptr<Quad> m_quadRoot;
			Chunk::MapChunk m_chunks;
			std::vector<Chunk*> m_updatedChunks;
			bool m_colliderNeedReset = false;
			bool m_hitByMouse = false;
			bool m_updateForAllChunksForced = false;
		};

	public:
		enum class QuadrantDepth
		{
			NotSet = -1
			, Initial = 0		// Quadrant included in the minimum depth of quadrants
			, Growing = 1		// Quadrant acquired after minimum deploy of world 
			, Cache = 2		// Invisible quadrant which are part of the cache pool of quadrants
		};

		static std::string statusToString(enum QuadrantStatus status);
		static std::string quadrantDepthToString(enum QuadrantDepth depth);

		QuadTree(GDN_TheWorld_Viewer* viewer, TheWorld_Utils::QuadrantPos quadrantId);
		~QuadTree();

		static std::string quadTypeToString(QuadType type);
		void onGlobalTransformChanged();

		void init(float cameraX, float cameraY, float cameraZ, float cameraYaw, float cameraPitch, float cameraRoll, bool setCamera, float cameraDistanceFromTerrainForced);
		void checkAndInitSeaQuadrant();
		void refreshTerrainData(float cameraX, float cameraY, float cameraZ, float cameraYaw, float cameraPitch, float cameraRoll, bool setCamera, float cameraDistanceFromTerrain);
		enum class UpdateStage
		{
			Stage1 = 1,
			Stage2 = 2,
			Stage3 = 3
		};
		void checkMouseHitOnTerrain();
		void checkMouseHit(enum QuadType type);
		void internalCheckMouseHit(Quad* quad);
		void update(Vector3 cameraPosInMap, enum UpdateStage updateStage, int& numSplitRequired, enum QuadType type);
		[[nodiscard]] Chunk* getChunkAt(Chunk::ChunkPos pos, enum Chunk::DirectionSlot dir, enum QuadType type) const;
		[[nodiscard]] Chunk* getChunkAt(Chunk::ChunkPos pos, enum QuadType type) const;
		bool isChunkOnBorderOfQuadrant(Chunk::ChunkPos pos, TheWorld_Utils::QuadrantPos& XMinusQuadrantPos, TheWorld_Utils::QuadrantPos& XPlusQuadrantPos, TheWorld_Utils::QuadrantPos& ZMinusQuadrantPos, TheWorld_Utils::QuadrantPos& ZPlusQuadrantPos) const;
		void addChunk(Chunk* chunk, enum QuadType type);
		void addChunkUpdate(Chunk* chunk, enum QuadType type);
		void clearChunkUpdate(enum QuadType type);
		std::vector<Chunk*>& getUpdatedChunks(enum QuadType type)
		{
			return m_quads[type]->m_updatedChunks;
		}
		void ForAllChunk(Chunk::ChunkAction& chunkAction, enum QuadType type);
		void dump(bool minimal);
		int getNumSplits()
		{
			if (!isValid())
				return 0;
			if (!isVisible())
				return 0;
			return m_numSplits;
		}
		int getNumJoins()
		{ 
			if (!isValid())
				return 0;
			if (!isVisible())
				return 0;
			return m_numJoins;
		}
		int getNumChunks(bool onlyVisible, enum QuadType type)
		{
			if (!isValid())
				return 0;

			if (onlyVisible && !isVisible())
				return 0;

			switch (type)
			{
			case QuadType::NotSet:
			case QuadType::NotUsed:
			{
				int num = 0;
				for (int i = 0; i < static_cast<int>(QuadType::NotUsed); i++)
				{
					if (containsQuadOfType(static_cast<enum QuadType>(i)))
					{
						num += getNumChunks(onlyVisible, static_cast<enum QuadType>(i));
					}
				}
				return num;
			}
			break;
			default:
			{
				int num = 0;
				if (containsQuadOfType(type))
				{
					Chunk::MapChunk::iterator itMapChunk;
					for (auto itMapChunk = m_quads[type]->m_chunks.begin(); itMapChunk != m_quads[type]->m_chunks.end(); itMapChunk++)
						num += static_cast<int>(itMapChunk->second.size());
				}
				return num;
			}
			break;
			}
			
		}
		int getNumActiveChunks(map<int, size_t>& mapNumActiveChunksPerLod, enum QuadType type)
		{
			//mapNumActiveChunksPerLod.clear();

			if (!isValid())
				return 0;

			if (!isVisible())
				return 0;

			switch (type)
			{
			case QuadType::NotSet:
			case QuadType::NotUsed:
			{
				int num = 0;
				for (int i = 0; i < static_cast<int>(QuadType::NotUsed); i++)
				{
					if (containsQuadOfType(static_cast<enum QuadType>(i)))
					{
						num += getNumActiveChunks(mapNumActiveChunksPerLod, static_cast<enum QuadType>(i));
					}
				}
				return num;
			}
			break;
			default:
			{
				int num = 0;
				if (containsQuadOfType(type))
				{
					Chunk::MapChunk::iterator itMapChunk;
					for (auto itMapChunk = m_quads[type]->m_chunks.begin(); itMapChunk != m_quads[type]->m_chunks.end(); itMapChunk++)
					{
						int numPerLod = 0;
						for (auto itMapChunkPerLod = itMapChunk->second.begin(); itMapChunkPerLod != itMapChunk->second.end(); itMapChunkPerLod++)
						{
							if (itMapChunkPerLod->second->isActive())
							{
								num++;
								numPerLod++;
							}
						}
						if (mapNumActiveChunksPerLod.contains(itMapChunk->first))
							mapNumActiveChunksPerLod[itMapChunk->first] += numPerLod;
						else
							mapNumActiveChunksPerLod[itMapChunk->first] = numPerLod;
					}
				}
				return num;
			}
			break;
			}
		}
		[[nodiscard]] Quadrant* getQuadrant() const
		{
			return m_worldQuadrant; 
		}
		[[nodiscard]] Ref<Material> getCurrentMaterial(enum QuadType type, int lod) const;
		//void setLookDevMaterial(enum class ShaderTerrainData::LookDev lookDev, enum class QuadType type, bool reload = false);
		void setRegularMaterial(enum QuadType type, bool reload = false);
		void reloadCurrentMaterial(enum QuadType type);
		void setQuadrantOptimizations(godot::Vector3& worldCameraWorldPos);
		bool resetMaterialParams(bool& lastProcessExecutionInterrupted, godot::Vector3& worldCameraWorldPos, bool force = false);
		[[nodiscard]] bool allNeighboursInitialized() const;
		[[nodiscard]] bool materialParamsNeedReset() const;
		void materialParamsNeedReset(bool b) const;
		bool updateCollider(enum QuadType type);
		[[nodiscard]] bool colliderNeedReset(enum QuadType type) const;
		void colliderNeedReset(bool b, enum QuadType type);
		bool updateMaterialParams(bool updateTerrainData = true);
		[[nodiscard]] bool materialParamsNeedUpdate() const;
		void materialParamsNeedUpdate(bool b, bool transformChanged = false) const;
		bool statusInitialized()
		{
			return status() == QuadrantStatus::initialized;
		}
		bool statusLoadTerrainDataFromCacheInProgress()
		{
			return status() == QuadrantStatus::loadTerrainDataFromCacheInProgress;
		}
		bool statusLoadTerrainDataFromCacheNeeded()
		{
			return status() == QuadrantStatus::loadTerrainDataFromCacheNeeded;
		}
		bool statusGetTerrainDataInProgress()
		{
			return status() == QuadrantStatus::getTerrainDataInProgress;
		}
		bool statusRefreshTerrainDataNeeded()
		{
			bool b = status() == QuadrantStatus::refreshTerrainDataNeeded;
			//if (b)
			//{
			//	b = status() == QuadrantStatus::refreshTerrainDataNeeded;
			//}
			return b;
		}
		bool statusRefreshTerrainDataInProgress()
		{
			return status() == QuadrantStatus::refreshTerrainDataInProgress;
		}
		bool statusUninitialized()
		{
			return status() == QuadrantStatus::uninitialized;
		}
		bool statusToErase()
		{
			//if (status() == QuadrantStatus::toErase)
			//	return status() == QuadrantStatus::toErase;
			//else
				return status() == QuadrantStatus::toErase;
		}
		[[nodiscard]] enum QuadrantStatus currentStatus() const
		{
			return m_status;
		}
		void checkSeaChunksToDelete();
		[[nodiscard]] bool statusInProgressOnServer() const;
		enum QuadrantStatus status();
		void setStatus(enum QuadrantStatus status);
		void setPrevStatus();
		void refreshSeaInfo();
		bool isValid()
		{
			//return status() == QuadrantStatus::initialized;
			return statusInitialized();
		}
		bool isRefreshingData()
		{
			if (status() == QuadrantStatus::loadTerrainDataFromCacheNeeded || status() == QuadrantStatus::loadTerrainDataFromCacheInProgress || status() == QuadrantStatus::refreshTerrainDataNeeded || status() == QuadrantStatus::refreshTerrainDataInProgress)
				return true;
			else
				return false;
		}
		bool isVisible()
		{
			if (statusToErase())
				return false;

			return m_isVisible; 
		}
		void setVisible(bool b)
		{
			if (m_isVisible != b)
			{
				m_isVisible = b;
				Collider* collider = m_worldQuadrant->getCollider();
				if (collider != nullptr)
				{
					if (b)
						collider->enable();
					else
						collider->disable();
				}
			}
		}
		void refreshTime(std::timespec& time)
		{
			m_refreshTime = time; 
		}
		[[nodiscard]] std::timespec getRefreshTime()  const
		{
			return m_refreshTime; 
		}
		void setTag(string tag)
		{
			m_tag = tag;
			m_worldQuadrant->m_quadrantPos.setTag(tag);
		}
		[[nodiscard]] std::string getTag() const
		{
			return m_tag;
		}
		Transform3D getInternalGlobalTransform() const;
		[[nodiscard]] GDN_TheWorld_Viewer* Viewer() const
		{
			return m_viewer; 
		}

		[[nodiscard]] GDN_TheWorld_Quadrant* getGDNQuadrant() const
		{
			return m_GDN_Quadrant;
		}

		Chunk::MapChunk& getChunks(enum QuadType type)
		{
			return m_quads[type]->m_chunks;
		}

		void setEditModeQuadrantSelected(bool b)
		{
			m_editModeQuadrantSelected = b;
		}

		[[nodiscard]] bool editModeQuadrantSelected() const
		{
			return m_editModeQuadrantSelected;
		}

		//enum class ShaderTerrainData::LookDev getLookDev(void) const
		//{
		//	return m_lookDev;
		//}

		void mouseHitOnTerrainChanged(godot::Vector3 mouseHit, bool hit);
		void mouseHitChanged(godot::Vector3 mouseHit, bool hit, enum QuadType type);
		void getAdjacentQuadrants(std::list<QuadTree*>& adjacentQuadrantsHit) const;

		[[nodiscard]] Quad* getQuadRoot(enum QuadType type) const
		{
			if (containsQuadOfType(type))
				return m_quads.at(type)->m_quadRoot.get();
			else
				return nullptr;
		}
		[[nodiscard]] bool forceRecalcOptimizationLevel() const
		{
			return m_forceRecalcOptimizationLevel;
		}

		void requestDelayedInit(float cameraX, float cameraY, float cameraZ, float cameraYaw, float cameraPitch, float cameraRoll, bool setCamera, float cameraDistanceFromTerrainForced)
		{
			my_assert(status() == QuadrantStatus::uninitialized && !m_initDelayedRequested);
			if (status() != QuadrantStatus::uninitialized || m_initDelayedRequested)
				throw(GDN_TheWorld_Exception(__FUNCTION__, std::string("Quadrant status not compliant: " + std::to_string(static_cast<int>(status()))).c_str()));

			m_initDelayedRequested = true;
			m_cameraX = cameraX;
			m_cameraY = cameraY;
			m_cameraZ = cameraZ;
			m_cameraYaw = cameraYaw;
			m_cameraPitch = cameraPitch;
			m_cameraRoll = cameraRoll;
			m_setCamera = setCamera;
			m_cameraDistanceFromTerrainForced = cameraDistanceFromTerrainForced;
		}
			
		[[nodiscard]] bool initDelayedRequested() const
		{
			return m_initDelayedRequested;
		}
			
		void initDelayed(bool force = false)
		{
			if (m_initDelayedRequested || force)
			{
				init(m_cameraX, m_cameraY, m_cameraZ, m_cameraYaw, m_cameraPitch, m_cameraRoll, m_setCamera, m_cameraDistanceFromTerrainForced);
				m_initDelayedRequested = false;
				PLOG_VERBOSE << "Initializing quadrant (delayed init): sending data for quadrant " << getQuadrant()->getPos().getIdStr() << " Hash=" << TheWorld_Utils::MeshCacheBuffer::meshIdToPrint1(getQuadrant()->getMeshId());
			}
		}

		[[nodiscard]] float getLastComputedDistanceFromCamera() const
		{
			return m_lastComputedQuadrantDistanceFromCamera;
		}

		[[nodiscard]] bool containsQuadOfType(enum QuadType type) const
		{
			if (m_quads.contains(type))
				return true;
			else
				return false;
		}

		[[nodiscard]] bool containsSeaChunks() const
		{
			return containsQuadOfType(QuadType::Sea);
		}

		[[nodiscard]] enum QuadrantDepth quadrantDepth() const
		{
			return m_quadrantDepth;
		}
		void quadrantDepth(enum QuadrantDepth p)
		{
			m_quadrantDepth = p;
		}
		[[nodiscard]] Quadrant::QuadrantTypeInGrid quadrantTypeInGrid() const
		{
			return m_quadrantTypeInGrid;
		}
		void quadrantTypeInGrid(Quadrant::QuadrantTypeInGrid p)
		{
			m_quadrantTypeInGrid = p;
		}
		[[nodiscard]] size_t numQuadrantsFromCameraQuadrant() const
		{
			return m_numQuadrantsFromCameraQuadrant;
		}
		void numQuadrantsFromCameraQuadrant(size_t n)
		{
			m_numQuadrantsFromCameraQuadrant = static_cast<int>(n);
		}

		void autoSaveRequired(bool b)
		{
			if (b)
				m_autoSaveRequired = b;
			else
				m_autoSaveRequired = b;
		}
		[[nodiscard]] bool autoSaveRequired() const
		{
			return m_autoSaveRequired;
		}
		[[nodiscard]] int canContainSea() const
		{
			return m_canContainSea;
		}
		void canContainSea(int i)
		{
			m_canContainSea = i;
		}

		[[nodiscard]] bool updateForAllChunksForced(enum QuadType type) const
		{
			if (containsQuadOfType(type))
			{
				return m_quads.at(type)->m_updateForAllChunksForced;
			}
			else
				return false;
		}
		void updateForAllChunksForced(enum QuadType type, bool b)
		{
			if (containsQuadOfType(type))
			{
				m_quads[type]->m_updateForAllChunksForced = b;
			}
		}
		void forceUpdateForAllChunks(enum QuadType type);

		[[nodiscard]] bool quadrantReady() const
		{
			return m_quadrantReady;
		}
		void quadrantReady(bool b)
		{
			m_quadrantReady = b;
		}

		bool managePostHeightsUpdateOperations(bool forceGlobalMapUpdate);

	private:
		void internalUpdate(Vector3 cameraPosInMap, Quad* quadTreeNode, enum UpdateStage updateStage, int& numSplitRequired, enum QuadType type);

	private:
		enum QuadrantStatus m_status;
		bool m_quadrantReady = false;
		enum QuadrantStatus m_prevStatus = QuadrantStatus::uninitialized;
		TheWorld_Viewer_Utils::MsTimePoint m_lastStatusChange;
		bool m_isVisible;
		std::string m_tag;
		GDN_TheWorld_Viewer* m_viewer;
		Quadrant* m_worldQuadrant;
		std::timespec m_refreshTime;
		GDN_TheWorld_Quadrant* m_GDN_Quadrant;
		bool m_editModeQuadrantSelected = false;
		//enum class ShaderTerrainData::LookDev m_lookDev;
		int m_canContainSea = QUADRANT_SEA_INFO_NOTSET;
		QuadrantDepth m_quadrantDepth = QuadrantDepth::NotSet;
		Quadrant::QuadrantTypeInGrid m_quadrantTypeInGrid = Quadrant::QuadrantTypeInGrid::NotSet;
		int m_numQuadrantsFromCameraQuadrant = -1;

		std::map<enum QuadType, std::unique_ptr<Quads>> m_quads;

		float m_lastComputedQuadrantDistanceFromCamera = 0;
		bool m_forceRecalcOptimizationLevel = false;

		// Terrain Quads/Chunks
		//std::unique_ptr<Quad> m_terrainQuadRoot;
		//Chunk::MapChunk m_mapTerrainChunk;
		//std::vector<Chunk*> m_vectTerrainChunkUpdate;
		//bool m_colliderNeedReset = false;
		//bool m_hitByMouse = false;

		// Sea
		//std::unique_ptr<Quad> m_seaQuadRoot;
		//Chunk::MapChunk m_seaMapChunk;
		//std::vector<Chunk*> m_vectSeaChunkUpdate;

		// Statistics
		int m_numSplits;
		int m_numJoins;
		int m_numLeaf;

		// init delayed
		bool m_initDelayedRequested = false;
		float m_cameraX = 0.0f;
		float m_cameraY = 0.0f;
		float m_cameraZ = 0.0f;
		float m_cameraYaw = 0.0f;
		float m_cameraPitch = 0.0f;
		float m_cameraRoll = 0.0f;
		bool m_setCamera = false;
		float m_cameraDistanceFromTerrainForced = 0.0f;

		bool m_autoSaveRequired = true;
	};
}
