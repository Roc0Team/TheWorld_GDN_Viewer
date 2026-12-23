#pragma once
#include "Viewer_Utils.h"

#pragma warning (push, 0)
#include <godot_cpp/classes/margin_container.hpp>
#include <godot_cpp/classes/panel_container.hpp>
#include <godot_cpp/classes/tab_container.hpp>
#include <godot_cpp/classes/scroll_container.hpp>
#include <godot_cpp/classes/popup_panel.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/line_edit.hpp>
#include <godot_cpp/classes/check_box.hpp>
#include <godot_cpp/classes/option_button.hpp>
#include <godot_cpp/classes/check_button.hpp>
#include <godot_cpp/classes/texture_rect.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/classes/ref.hpp>
#include <godot_cpp/classes/style_box_flat.hpp>
#include <godot_cpp/classes/style_box_empty.hpp>
#include <godot_cpp/classes/h_split_container.hpp>
#include <godot_cpp/classes/sub_viewport.hpp>
#include <godot_cpp/classes/sprite2d.hpp>
#include <godot_cpp/classes/h_slider.hpp>
#include <godot_cpp/classes/sphere_mesh.hpp>
#pragma warning (pop)

#include <WorldModifier.h>

namespace godot
{
	//class GDN_TheWorld_Viewer;

	constexpr float Overlay_Thickness = 10.0f;
	
	class GDN_TheWorld_Edit : public godot::Container, public TheWorld_Utils::ThreadInitDeinit, public TheWorld_ClientServer::ClientCallback
	{
		GDCLASS(GDN_TheWorld_Edit, Container) // NOLINT(modernize-use-auto): GDCLASS macro argument is a type name

	public:

		class Overlay : public godot::Node3D
		{
			GDCLASS(Overlay, Node3D) // NOLINT(modernize-use-auto): GDCLASS macro argument is a type name

		public:
			class QuadrantOverlay : public godot::Node3D
			{
				GDCLASS(QuadrantOverlay, Node3D) // NOLINT(modernize-use-auto): GDCLASS macro argument is a type name
			
			public:
			
				class LevelCurve
				{
				public:
					class Track
					{
					public:
						Track(QuadrantOverlay* quadrantOverlay, LevelCurve* levelCurve, size_t trackIndex, bool isVisible) : m_quadrantOverlay(quadrantOverlay), m_levelCurve(levelCurve), m_trackIndex(trackIndex), m_isVisible(isVisible) {}
						~Track()
						{
							if (m_segmentLine != nullptr)
							{
								godot::Node* parent = m_segmentLine->get_parent();
								if (parent != nullptr)
									parent->remove_child(m_segmentLine);
								m_segmentLine->queue_free();
								m_segmentLine = nullptr;
							}
							if (m_dynamicTube != nullptr)
							{
								godot::Node* parent = m_dynamicTube->get_parent();
								if (parent != nullptr)
									parent->remove_child(m_dynamicTube);
								m_dynamicTube->queue_free();
								m_dynamicTube = nullptr;
							}
						}
						
						[[nodiscard]] int getlastPointIndexDrawed() const
						{
							return m_lastPointIndexDrawed;
						}

						void addPoint(const godot::Vector3& point, int pointIndex, size_t trackIndex)
						{
							// SegmentLine3D
							//if (pointIndex == 0)
							//	getSegmentLine()->clear_points();
							//getSegmentLine()->add_point(point);

							// DynamicTube3D
							if (pointIndex == 0)
								getDynamicTube()->clear_segments();
							getDynamicTube()->add_segment_point(point);

							m_lastPointIndexDrawed = pointIndex;
						}
						
						void setPoints(const godot::Vector<godot::Vector3>& points, size_t trackIndex)
						{
							// SegmentLine3D
							//getSegmentLine()->set_points(points);
							
							// DynamicTube3D
							getDynamicTube()->clear_segments();
							for (auto& point : points)
								getDynamicTube()->add_segment_point(point);
							getDynamicTube()->rebuild_mesh();
							if (trackIndex == 0)
								getDynamicTube()->set_color(GDN_TheWorld_Globals::g_color_red);
							else if (trackIndex == 1)
								getDynamicTube()->set_color(GDN_TheWorld_Globals::g_color_green);
							else if (trackIndex == 2)
								getDynamicTube()->set_color(GDN_TheWorld_Globals::g_color_blue);
							else if (trackIndex == 3)
								getDynamicTube()->set_color(GDN_TheWorld_Globals::g_color_cyan);
							else if (trackIndex == 4)
								getDynamicTube()->set_color(GDN_TheWorld_Globals::g_color_yellow);
							else if (trackIndex == 5)
								getDynamicTube()->set_color(GDN_TheWorld_Globals::g_color_darksea_green);
							else
							{
								getDynamicTube()->set_color(GDN_TheWorld_Globals::g_color_yellow_apricot);
							}
						}

						void setVisible(bool visible)
						{
							m_isVisible = visible;
							if (m_segmentLine != nullptr)
								m_segmentLine->set_visible(m_isVisible);
							if (m_dynamicTube != nullptr)
								m_dynamicTube->set_visible(m_isVisible);
						}

					private:
						SegmentLine3D* getSegmentLine()
						{
							if (m_segmentLine == nullptr)
							{
								m_segmentLine = memnew(SegmentLine3D);
								m_quadrantOverlay->add_child(m_segmentLine);
								m_segmentLine->set_name("SegmentLine_Height" + godot::String::num_int64(static_cast<int64_t>(m_levelCurve->height())) + "_Track" + godot::String::num_int64(m_trackIndex));
								m_segmentLine->set_visible(m_isVisible);
							}
							return m_segmentLine;
						}

						DynamicTube3D* getDynamicTube()
						{
							if (m_dynamicTube == nullptr)
							{
								m_dynamicTube = memnew(DynamicTube3D);
								m_quadrantOverlay->add_child(m_dynamicTube);
								m_dynamicTube->set_name("SegmentLine_Height" + godot::String::num_int64(static_cast<int64_t>(m_levelCurve->height())) + "_Track" + godot::String::num_int64(m_trackIndex));
								m_dynamicTube->set_visible(m_isVisible);
								m_dynamicTube->set_mode(DynamicTube3D::MODE_INFINITE);
								m_dynamicTube->set_thickness(Overlay_Thickness);
								m_dynamicTube->set_tube_sides(12);
							}
							return m_dynamicTube;
						}

					private:
						QuadrantOverlay* m_quadrantOverlay = nullptr;
						LevelCurve* m_levelCurve = nullptr;
						size_t m_trackIndex = 0;
						int m_lastPointIndexDrawed = -1;
						SegmentLine3D* m_segmentLine = nullptr;
						DynamicTube3D* m_dynamicTube = nullptr;
						bool m_isVisible = true;
					};

				public:
					LevelCurve(QuadrantOverlay* quadrantOverlay, std::time_t timestamp, float height, bool isVisible) : m_quadrantOverlay(quadrantOverlay), m_timestamp(timestamp), m_height(height), m_isVisible(isVisible) {}
					~LevelCurve()
					{
						clear();
					}

					Track* getTrack(size_t idx)
					{
						if (m_tracks.find(idx) == m_tracks.end())
						{
							m_tracks[idx] = std::make_unique<Track>(m_quadrantOverlay, this, idx, m_isVisible);
						}
						return m_tracks[idx].get();
					}

					[[nodiscard]] std::time_t timestamp() const
					{
						return m_timestamp;
					}

					[[nodiscard]] bool isEmpty() const
					{
						return m_tracks.empty();
					}

					[[nodiscard]] float height() const
					{
						return m_height;
					}

					void clear()
					{
						m_tracks.clear();

						for (auto& mesh_instance : m_borderSquares)
						{
							godot::Node* parent = mesh_instance->get_parent();
							if (parent != nullptr)
								parent->remove_child(mesh_instance);
							mesh_instance->queue_free();
						}
						m_borderSquares.clear();
					}

					void addBorderSquare(const godot::Vector3& p1)
					{
						godot::Ref<godot::SphereMesh> sphere_mesh;
						sphere_mesh.instantiate();
						sphere_mesh->set_radial_segments(16);
						float radius = Overlay_Thickness * 3.0f;
						sphere_mesh->set_radius(radius);
						sphere_mesh->set_height(radius * 2.0f);

						godot::Ref<godot::StandardMaterial3D> material;
						material.instantiate();
						material->set_albedo(GDN_TheWorld_Globals::g_color_black);
						material->set_cull_mode(BaseMaterial3D::CULL_BACK);

						MeshInstance3D* mesh_instance = memnew(MeshInstance3D);
						mesh_instance->set_mesh(sphere_mesh);
						m_quadrantOverlay->add_child(mesh_instance);
						mesh_instance->set_material_override(material);
						mesh_instance->set_visible(m_isVisible);
						mesh_instance->set_position(p1);
						m_borderSquares.push_back(mesh_instance);
					}

					void setVisible(bool visible)
					{
						m_isVisible = visible;

						for (auto& [idx, track] : m_tracks)
						{
							if (track != nullptr)
							{
								track->setVisible(visible);
							}
						}

						for (auto& mesh_instance : m_borderSquares)
						{
							mesh_instance->set_visible(visible);
						}
					}

				private:
					QuadrantOverlay* m_quadrantOverlay = nullptr;
					std::time_t m_timestamp = 0;
					float m_height = 0.0f;
					std::map<size_t, std::unique_ptr<Track>> m_tracks;
					std::vector<godot::MeshInstance3D*> m_borderSquares;
					bool m_isVisible = true;
				};
			
			protected:
				//
				// Godot Standard Functions
				//
				static void _bind_methods() {}
				//void _notification(int p_what) {}

			public:
				//
				// Godot Standard Functions
				//
				void _ready() override
				{
					m_ready = true;
				}
				//virtual void _process(double _delta) override {}
				//virtual void _physics_process(double _delta) override {}
				//virtual void _input(const Ref<InputEvent>& event) override {}
				//virtual void _unhandled_input(const Ref<InputEvent>& event) override {}

			public:
				QuadrantOverlay() {}
				~QuadrantOverlay() override {}
				void init(Overlay* overlay)
				{
					m_overlay = overlay;
					m_levelCurves.clear();
				}

				LevelCurve* getLevelCurve(float height, std::time_t timestamp, bool isVisible)
				{
					auto levelCurve = m_levelCurves.find(height);
					if (levelCurve == m_levelCurves.end())
					{
						m_levelCurves[height] = std::make_unique<LevelCurve>(this, timestamp, height, isVisible);
					}
					else
					{
						// check if the level curve is outdated
						if (timestamp > 0 && timestamp != levelCurve->second->timestamp())
						{
							// remove the old level curve and create a new one
							m_levelCurves.erase(levelCurve);
							m_levelCurves[height] = std::make_unique<LevelCurve>(this, timestamp, height, isVisible);
						}
					}
					return m_levelCurves[height].get();
				}

				std::map<float, std::unique_ptr<LevelCurve>>& getLevelCurves()
				{
					return m_levelCurves;
				}

			private:
				Overlay* m_overlay = nullptr;
				bool m_ready = false;
				std::map<float, std::unique_ptr<LevelCurve>> m_levelCurves;
			};

		protected:
			//
			// Godot Standard Functions
			//
			static void _bind_methods() {}
			//void _notification(int p_what) {}
		
		public:
			//
			// Godot Standard Functions
			//
			void _ready() override
			{
				m_ready = true;
			}
			void _process(double _delta) override;
			//virtual void _physics_process(double _delta) override {};
			//virtual void _input(const Ref<InputEvent>& event) override {}
			//virtual void _unhandled_input(const Ref<InputEvent>& event) override {}

			Overlay() {}
			~Overlay() override
			{
				deinit();
			}
			void init(GDN_TheWorld_Edit* edit, GDN_TheWorld_Viewer* viewer)
			{
				m_edit = edit;
				m_viewer = viewer;
			}
			void deinit()
			{
				for (auto& [pos, quadrantOverlay] : m_quadrantOverlays)
				{
					if (quadrantOverlay != nullptr)
					{
						godot::Node* parent = quadrantOverlay->get_parent();
						if (parent != nullptr)
							parent->remove_child(quadrantOverlay);
						quadrantOverlay->queue_free();
					}
				}
				m_quadrantOverlays.clear();
				
				m_edit = nullptr;
				m_viewer = nullptr;
			}

			QuadrantOverlay* getQuadrantOverlay(TheWorld_Utils::QuadrantPos pos, bool createIfNotExist = true)
			{
				if (not m_quadrantOverlays.contains(pos))
				{
					if (not createIfNotExist)
						return nullptr;
					QuadrantOverlay* newQuadrantOverlay = memnew(QuadrantOverlay);
					this->add_child(newQuadrantOverlay);
					newQuadrantOverlay->set_name(pos.getName().c_str());
					newQuadrantOverlay->init(this);
					newQuadrantOverlay->set_visible(true);
					newQuadrantOverlay->set_global_position(m_viewer->worldPosToGlobalPos(godot::Vector3(pos.getLowerXGridVertex(), 0.0f, pos.getLowerZGridVertex())));
					m_quadrantOverlays[pos] = newQuadrantOverlay;
				}
				return m_quadrantOverlays[pos];
			}

			enum class QuadrantOverlayAction
			{
				refreshAll = 0,
				refreshLevelCurves = 1,
				refreshLevelCurvesVisibility = 2,
				clearAll = 3,
				clearLevelCurves = 4,
			};
			void refreshQuadrantOverlay(QuadTree* quadTree, enum QuadrantOverlayAction quadrantOverlayAction);
			void clearQuadrantOverlay(QuadTree* quadTree, enum QuadrantOverlayAction quadrantOverlayAction);
			void addQuadrantOverlayAction(TheWorld_Utils::QuadrantPos pos, enum QuadrantOverlayAction quadrantOverlayAction)
			{
				std::lock_guard<std::recursive_mutex> lock(m_mtxQuadrantOveralyActions);
				m_quadrantOverlaysToRefresh[pos] = quadrantOverlayAction;
			}

		private:
			GDN_TheWorld_Edit* m_edit = nullptr;
			std::recursive_mutex m_mtxQuadrantOveralyActions;
			GDN_TheWorld_Viewer* m_viewer = nullptr;
			bool m_ready = false;

			std::map<TheWorld_Utils::QuadrantPos, QuadrantOverlay*> m_quadrantOverlays;
			std::time_t m_lastQuadrantOverlayMapCheck = 0;

			std::map<TheWorld_Utils::QuadrantPos, enum QuadrantOverlayAction> m_quadrantOverlaysToRefresh;
		};

		class InnerData
		{
		public:
			class SelTexturePanel
			{
			public:
				class TextureItemPanel
				{
				public:
					TextureItemPanel()
					{
						m_panel = nullptr;
						m_idx = -1;
						m_selected = false;
					}
					~TextureItemPanel()
					{
					}

				public:
					godot::PanelContainer* m_panel;
					int32_t m_idx;
					bool m_selected;
				};

			public:
				SelTexturePanel()
				{
					m_openSelTexturesRequired = false;
					m_closeSelTexturesRequired = false;
					m_changeTextureRequired = false;
					m_wnd = nullptr;
				}
				~SelTexturePanel()
				{
				}

			public:
				bool m_openSelTexturesRequired;
				bool m_closeSelTexturesRequired;
				bool m_changeTextureRequired;
				std::string m_selectedTexSlotName;
				std::string m_selectedTexName;
				std::string m_newTexSlotName;
				std::string m_newTexName;
				godot::Window* m_wnd;
				std::map<std::string, std::unique_ptr<TextureItemPanel>> m_textureItems;
			};

		public:
			InnerData()
			{
				m_selTexturePanel = std::make_unique<SelTexturePanel>();
				m_mainPanelContainer = nullptr;
				m_mainTabContainer = nullptr;
				m_mainTerrainScrollContainer = nullptr;
				m_terrGenerationVBoxContainer = nullptr;
				m_terrGenerationButton = nullptr;
				m_quadrantTextureEditVBoxContainer = nullptr;
				m_quadrantTextureEditButton = nullptr;
				m_seed = nullptr;
				m_frequency = nullptr;
				m_fractalOctaves = nullptr;
				m_fractalLacunarity = nullptr;
				m_fractalGain = nullptr;
				m_fractalWeightedStrength = nullptr;
				m_fractalPingPongStrength = nullptr;
				m_amplitudeLabel = nullptr;
				m_scaleFactorLabel = nullptr;
				m_elapsedLabel = nullptr;
				m_elapsed1Label = nullptr;
				m_message = nullptr;
				m_terrTypeOptionButton = nullptr;
				m_lowElevationTexPanel = nullptr;
				m_highElevationTexPanel = nullptr;
				m_dirtTexPanel = nullptr;
				m_rocksTexPanel = nullptr;
				m_lowElevationTex = nullptr;
				m_highElevationTex = nullptr;
				m_dirtTex = nullptr;
				m_rocksTex = nullptr;
				m_lowElevationTexSelected = false;
				m_highElevationTexSelected = false;
				m_dirtTexSelected = false;
				m_rocksTexSelected = false;
				m_onGoing = false;
				m_mouseInsideEditPanel = false;
				m_slopeVerticalFactor = nullptr;
				m_slopeFlatFactor = nullptr;
				m_dirtOnRocksFactor = nullptr;
				//m_highElevationFactor = nullptr;
				//m_lowElevationFactor = nullptr;
				m_splatMapMode = nullptr;
			}
			~InnerData()
			{
			}

		public:
			godot::Ref<godot::StyleBoxFlat> m_styleBoxSelectedFrame;
			godot::Ref<godot::StyleBoxFlat> m_styleBoxHighlightedFrame;

			godot::Control* m_mainPanelContainer;
			godot::Control* m_mainTabContainer;
			godot::ScrollContainer* m_mainTerrainScrollContainer;
			godot::Control* m_mainScrolledVBoxContainer = nullptr;
			godot::Control* m_mainFixedVBoxContainer = nullptr;
			godot::Label* m_dummyLabel = nullptr;

			godot::Label* m_elapsedLabel;
			godot::Label* m_elapsed1Label;

			godot::Label* m_numQuadrantToSaveLabel = nullptr;
			godot::Label* m_numQuadrantToUploadLabel = nullptr;
			godot::Label* m_numQuadrantToBlendLabel = nullptr;
			godot::Label* m_numQuadrantLocked = nullptr;

			godot::Label* m_message;
			godot::String m_lastMessage;

			godot::Label* m_textureOverflowSizeLabel_1 = nullptr;
			godot::HSlider* m_textureOverflowSizeHSlider = nullptr;
			godot::Label* m_textureOverflowSizeLabel_2 = nullptr;

			//godot::CheckBox* m_allCheckBox = nullptr;
			//godot::CheckBox* m_collisonHiResGridCheckBox = nullptr;
			//godot::CheckBox* m_collisonLowResGridCheckBox = nullptr;
			godot::OptionButton* m_terrTypeOptionButton;
			godot::Button* m_generateTerrButton = nullptr;
			godot::CheckButton* m_terrTypeButton = nullptr;
			//godot::OptionButton* m_lookDevOptionButton = nullptr;

			godot::Button* m_serverInfoButton = nullptr;
			godot::Control* m_serverInfoVBoxContainer = nullptr;
			godot::Label* m_procgenHeader = nullptr;
			godot::Label* m_procgenStatus = nullptr;
			godot::Label* m_procgenClient = nullptr;
			godot::Label* m_procgenLevel = nullptr;
			godot::Label* m_procgenHeightsProgress = nullptr;
			godot::Label* m_procgenBlendProgress = nullptr;
			godot::Label* m_procgenMinMaxProgress = nullptr;
			godot::Label* m_procgenClientElabProgress = nullptr;
			TimerMs m_procgenClock;

			godot::Button* m_terrainInfoButton = nullptr;
			godot::Control* m_terrainInfoVBoxContainer = nullptr;
			godot::CheckBox* m_showGizmo = nullptr;
			godot::CheckBox* m_showNormal = nullptr;
			godot::CheckBox* m_showPosition = nullptr;
			godot::CheckBox* m_showTerrain = nullptr;
			godot::CheckBox* m_showSea = nullptr;
			godot::CheckBox* m_showFog = nullptr;
			godot::CheckBox* m_showChunks = nullptr;
			godot::CheckBox* m_showWireframe = nullptr;
			godot::CheckBox* m_highlightHitQuadrant = nullptr;
			godot::CheckBox* m_gridON = nullptr;
			godot::CheckBox* m_castRay = nullptr;
			godot::CheckBox* m_showLevelCurves = nullptr;
			godot::Label* m_mouseHitInfoLabel = nullptr;
			godot::Label* m_hitQuadInfoLabel = nullptr;
			godot::Label* m_selQuadInfoLabel = nullptr;
			godot::CheckBox* m_selQuadSeaCheckBox = nullptr;
			bool m_pressedViaCode = false;

			godot::Button* m_terrGenerationButton = nullptr;
			godot::Control* m_terrGenerationVBoxContainer = nullptr;
			godot::LineEdit* m_seed = nullptr;
			godot::LineEdit* m_frequency = nullptr;
			godot::LineEdit* m_fractalOctaves = nullptr;
			godot::LineEdit* m_fractalLacunarity = nullptr;
			godot::LineEdit* m_fractalGain = nullptr;
			godot::LineEdit* m_fractalWeightedStrength = nullptr;
			godot::LineEdit* m_fractalPingPongStrength = nullptr;
			godot::LineEdit* m_amplitudeBlendFactor = nullptr;
			godot::LineEdit* m_blendCycles = nullptr;
			godot::LineEdit* m_blendingBendingFactor = nullptr;
			godot::LineEdit* m_minRandomBendingExtension = nullptr;
			godot::LineEdit* m_maxRandomBendingExtension = nullptr;
			godot::LineEdit* m_amplitudeLabel = nullptr;
			godot::LineEdit* m_scaleFactorLabel = nullptr;
			godot::CheckBox* m_ignoreDesideredMinHeightLabel = nullptr;
			godot::LineEdit* m_desideredMinHeightLabel = nullptr;
			godot::LineEdit* m_postGenerateElevationLabel = nullptr;

			godot::Button* m_terrBlendingButton = nullptr;
			godot::Control* m_terrBlendingVBoxContainer = nullptr;
			//godot::CheckBox* m_blendAllCheckBox = nullptr;
			godot::CheckBox* m_checkBlend = nullptr;
			godot::CheckBox* m_fullCheckBlend = nullptr;
			godot::CheckBox* m_autoBlendCheckBox = nullptr;

			godot::Control* m_quadrantTextureEditVBoxContainer;
			godot::Button* m_quadrantTextureEditButton;

			godot::LineEdit* m_slopeVerticalFactor;
			godot::LineEdit* m_slopeFlatFactor;
			godot::LineEdit* m_dirtOnRocksFactor;
			//godot::LineEdit* m_highElevationFactor;
			//godot::LineEdit* m_lowElevationFactor;
			godot::LineEdit* m_splatMapMode;
			godot::LineEdit* m_groundLayout = nullptr;
			godot::PanelContainer* m_lowElevationTexPanel;
			godot::PanelContainer* m_highElevationTexPanel;
			godot::PanelContainer* m_dirtTexPanel;
			godot::PanelContainer* m_rocksTexPanel;
			godot::TextureRect* m_lowElevationTex;
			godot::TextureRect* m_highElevationTex;
			godot::TextureRect* m_dirtTex;
			godot::TextureRect* m_rocksTex;
			godot::Label* m_lowElevationTexName = nullptr;
			godot::Label* m_highElevationTexName = nullptr;
			godot::Label* m_dirtTexName = nullptr;
			godot::Label* m_rocksTexName = nullptr;
			godot::Label* m_lowElevationLayoutName = nullptr;
			godot::Label* m_highElevationLayoutName = nullptr;
			godot::Label* m_dirtLayoutName = nullptr;
			godot::Label* m_rocksLayoutName = nullptr;
			bool m_lowElevationTexSelected;
			bool m_highElevationTexSelected;
			bool m_dirtTexSelected;
			bool m_rocksTexSelected;

			QuadTree* m_quadTreeHit = nullptr;
			int m_lastOptimizationLevelDisplayed = -1;
			int m_lastHiResCollisionGridDisplayed = -1;
			std::string m_elapsed;
			bool m_onGoing;
			std::string m_minHeightStr;
			std::string m_maxHeightStr;
			//std::string m_canContainSeaStr;
			std::string m_counterStr;
			std::string m_note1Str;
			std::string m_note2Str;
			godot::Vector3 m_mouseHitPos;
			std::string m_mouseQuadHitStr;
			std::string m_mouseQuadHitPosStr;
			std::string m_mouseQuadSelStr;
			std::string m_mouseQuadSelPosStr;
			std::map<TheWorld_Utils::QuadrantPos, bool> m_mapQuadrantsToBlend;
			std::recursive_mutex m_mtxMapQuadrantsToBlend;
			std::map<TheWorld_Utils::QuadrantPos, bool> m_mapQuadToSave;
			std::recursive_mutex m_mtxMapQuadToSave;
			std::map<TheWorld_Utils::QuadrantPos, bool> m_mapQuadToDelayedBlend;
			std::recursive_mutex m_mtxMapQuadToDelayedBlend;

			std::unique_ptr<SelTexturePanel> m_selTexturePanel;

			bool m_mouseInsideEditPanel;

			std::map<size_t, std::map<int, TheWorld_Utils::MapManagerProceduralGenerationStatus>> m_serverProceGenStatusMap;
			bool m_waitingForServerGen = false;
			bool m_serverProceGenStatusMapChanged = false;

			enum TheWorld_Utils::TerrainEdit::TerrainType m_selectedTerrainType = TheWorld_Utils::TerrainEdit::TerrainType::notset;

			std::map<TheWorld_Utils::TerrainEdit::TerrainType, godot::Ref<godot::Texture2D>> m_terrainTypeIcons;

			godot::Ref<godot::ImageTexture> m_dragCursorShape;
			godot::Vector2 m_dragCursorShapeSize;
			
			bool m_showLevelCurvesRequired = false;
		};

		enum class Margin {
			MARGIN_LEFT,
			MARGIN_TOP,
			MARGIN_RIGHT,
			MARGIN_BOTTOM
		};

	protected:
		static void _bind_methods();
		void _notification(int p_what);
		void _init();

	public:
		GDN_TheWorld_Edit();
		~GDN_TheWorld_Edit() override;
		void init(GDN_TheWorld_Viewer* viewer);
		void deinit();

		template <class T> T* createControl(godot::Node* parent, std::string name = "", godot::String text = "", std::string signal = "", godot::Object* callableObject = nullptr, std::string callableMethod = "", godot::Variant custom1 = "", godot::Variant custom2 = "", godot::Variant custom3 = "", Color selfModulateColor = Color(0.0f, 0.0f, 0.0f, 0.0f));
			
		void threadInit() override {}
		void threadDeinit() override {}

		//
		// Godot Standard Functions
		//
		void _ready() override;
		void _process(double _delta) override;
		void _physics_process(double _delta) override;
		void _input(const Ref<InputEvent>& event) override;
		void _unhandled_input(const Ref<InputEvent>& event) override;

		void replyFromServer(TheWorld_ClientServer::ClientServerExecution& reply) override;

		//
		// Test
		//
		//String hello(String target1, String target2, int target3)
		//{
		//	return String("Test, {0} {1} {2}!").format(Array::make(target1, target2, target3)); 
		//};

		[[nodiscard]] bool initialized() const
		{
			return m_initialized;
		}
		godot::Window* initSelTexturePanel();
		void expandServerInfoPanel();
		void compressServerInfoPanel();
		void expandTerrainGenerationPanel();
		void compressTerrainGenerationPanel();
		void voidSignalManager(godot::Object* obj, godot::String signal, godot::String className, int instanceId, godot::String objectName, godot::Variant custom1, godot::Variant custom2, godot::Variant custom3);
		void guiInputEvent(const godot::Ref<godot::InputEvent>& event, godot::Object* obj, godot::String signal, godot::String className, int instanceId, godot::String objectName, godot::Variant custom1, godot::Variant custom2, godot::Variant custom3) const;
		void toggledSignalManager(const bool pressed, godot::Object* obj, godot::String signal, godot::String className, int instanceId, godot::String objectName, godot::Variant custom1, godot::Variant custom2, godot::Variant custom3) const;
		void m_textureOverflowSizeHSliderValueChanged(double d) const;
		void controlNeedResize();
		void setSizeUI();
		void changeTextureAction() const;
		void editModeGenerateAction();
		void editModeSetTerrType() const;
		void editModeLockQuadrantAndNeighbours(TheWorld_Utils::QuadrantPos pos, std::map<TheWorld_Utils::QuadrantPos, std::shared_ptr<Quadrant::InternalQuadrantDataLockHolder>>& lockedQuadrants, size_t maxDistance = 1);
		void editModeUnlockQuadrants(std::map<TheWorld_Utils::QuadrantPos, std::shared_ptr<Quadrant::InternalQuadrantDataLockHolder>>& lockedQuadrants);
		//void editModeBlendQuadrantAndNeighbours(TheWorld_Utils::QuadrantPos pos, std::map<TheWorld_Utils::QuadrantPos, std::shared_ptr<Quadrant::InternalQuadrantDataLockHolder>>& lockedQuadrants, size_t maxDistance = 1);
		bool blendAction(TheWorld_Utils::QuadrantPos blendingPos,
							bool sync,
							bool automaticBlending,
							bool saveAndUpload,
							bool updateUI,
							bool lockEditingTerrainData,
							bool& quadrantBusy,
							bool overrideBlendingParameters,
							bool unlockQuadrants,
							std::map<TheWorld_Utils::QuadrantPos, std::shared_ptr<Quadrant::InternalQuadrantDataLockHolder>>& lockedQuadrants);
		[[nodiscard]] bool checkBlend() const;
		[[nodiscard]] bool autoBlendPermitted() const;
		void editModeBlendAction();
		void editModeSaveAction();
		void editModeUploadAction();
		void editModeStopAction();
		void editModeResetAction();
		void editModeReloadShader() const;
		void editModeSelectTerrainTypeAction(int32_t index);

		void editModeGenerate();
		void editModeBlend();
		void editModeSave();
		void editModeUpload();
		bool editModeUploadModifiedWorldQuadrants(GDN_TheWorld_Map* map);
		void editModeUploadMapQuadrantOverrides(GDN_TheWorld_Map* map);
		
		[[nodiscard]] size_t numQuadrantsRequiringMapModding() const;

		void prepareHeightsForQuadrantBlend(Quadrant* quadrant, TheWorld_Utils::MeshCacheBuffer::CacheQuadrantData* quadrantData, TheWorld_Utils::MemoryBuffer* terrainEditValuesBuffer, bool overrideBlendingParameters) const;
		void prepareHeightsForQuadrantBlend(std::shared_ptr<Quadrant::InternalQuadrantDataLockHolder> lockHolder, TheWorld_Utils::MeshCacheBuffer::CacheQuadrantData* quadrantData, TheWorld_Utils::MemoryBuffer* terrainEditValuesBuffer, bool overrideBlendingParameters) const;
		//QuadTree* prepareHeightsForQuadrantBlend(bool* lockAcquired, TheWorld_Utils::QuadrantPos* pos, TheWorld_Utils::MeshCacheBuffer::CacheQuadrantData* quadrantData, TheWorld_Utils::MemoryBuffer* terrainEditValuesBuffer);
		bool quadrantBlendPostOperations(TheWorld_Utils::MeshCacheBuffer::CacheQuadrantData& quadrantData, Quadrant* quadrant, TheWorld_Utils::MemoryBuffer& terrainEditValuesBuffer) const;
		bool quadrantBlendPostOperations(TheWorld_Utils::MeshCacheBuffer::CacheQuadrantData& quadrantData, std::shared_ptr<Quadrant::InternalQuadrantDataLockHolder> lockHolder, TheWorld_Utils::MemoryBuffer& terrainEditValuesBuffer) const;
		void manageSaveAndUploadAfterBlending(Quadrant* quadrant) const;

		[[nodiscard]] godot::Ref<godot::Texture2D> getTextureByTerrainType(TheWorld_Utils::TerrainEdit::TerrainType terrainType) const;

		void setTerrainEditValues(TheWorld_Utils::TerrainEdit& terrainEdit, TheWorld_Utils::QuadrantPos quadrantPos, bool activateEditingMap = true);

		void editModeMouseEnteredEditPanel();
		void editModeMouseExitedEditPanel();
		void setUIAcceptFocus(bool b);
		[[nodiscard]] bool UIAcceptingFocus() const;

		void resetPanelsOnQuadrantDeselection();
		
		void resetSeed() const;
		void setSeed(int seed) const;
		[[nodiscard]] int seed() const;
		void resetFrequency() const;
		void setFrequency(float frequency) const;
		[[nodiscard]] float frequency() const;
		void resetOctaves() const;
		void setOctaves(int octaves) const;
		[[nodiscard]] int octaves() const;
		void resetLacunarity() const;
		void setLacunarity(float lacunarity) const;
		[[nodiscard]] float lacunarity() const;
		void resetGain() const;
		void setGain(float gain) const;
		[[nodiscard]] float gain() const;
		void resetWeightedStrength() const;
		void setWeightedStrength(float weightedStrength) const;
		[[nodiscard]] float weightedStrength() const;
		void resetPingPongStrength() const;
		void setPingPongStrength(float pingPongStrength) const;
		[[nodiscard]] float pingPongStrength() const;
		[[nodiscard]] bool amplitudeBlendFactorValid() const;
		void resetAmplitudeBlendFactor() const;
		void setAmplitudeBlendFactor(float amplitudeBlendFactor) const;
		[[nodiscard]] float amplitudeBlendFactor() const;
		void resetBlendingCycles() const;
		void setBlendingCycles(size_t blendingCycles) const;
		[[nodiscard]] size_t blendingCycles() const;
		void resetBlendingBendingFactor() const;
		void setBlendingBendingFactor(float blendingBendingFactor) const;
		[[nodiscard]] float blendingBendingFactor() const;
		void resetMinRandomBendingExtension() const;
		void setMinRandomBendingExtension(float minRandomBendingExtension) const;
		[[nodiscard]] float minRandomBendingExtension() const;
		void resetMaxRandomBendingExtension() const;
		void setMaxRandomBendingExtension(float maxRandomBendingExtension) const;
		[[nodiscard]] float maxRandomBendingExtension() const;
		void resetAmplitude() const;
		void setAmplitude(unsigned int amplitude) const;
		[[nodiscard]] unsigned int amplitude() const;
		void resetScaleFactor() const;
		void setScaleFactor(float scaleFactor) const;
		[[nodiscard]] float scaleFactor() const;
		void resetIgnoreDesideredMinHeight() const;
		void setIgnoreDesideredMinHeight(bool ignoreDesideredMinHeight) const;
		[[nodiscard]] bool ignoreDesideredMinHeight() const;
		void resetDesideredMinHeight() const;
		void setDesideredMinHeight(float desideredMinHeight) const;
		[[nodiscard]] float desideredMinHeight() const;
		void resetPostGenerateElevation() const;
		void setPostGenerateElevation(float postGenerateElevation) const;
		[[nodiscard]] float postGenerateElevation() const;
		void setMinHeight(float minHeight);
		void setMaxHeight(float maxHeight);
		void resetSelectedTerrainType();
		void setSelectedTerrainType(enum TheWorld_Utils::TerrainEdit::TerrainType terrainType);
		void setElapsed(size_t elapsed, bool onGoing);
		//size_t elapsed(void);
		void setCounter(size_t curr, size_t all);
		void setNote1(size_t num);
		void setNote2(std::string msg);
		void resetSlopeVerticalFactor() const;
		void setSlopeVerticalFactor(float value) const;
		[[nodiscard]] float slopeVerticalFactor() const;
		void resetSlopeFlatFactor() const;
		void setSlopeFlatFactor(float value) const;
		[[nodiscard]] float slopeFlatFactor() const;
		void resetDirtOnRocksFactor() const;
		void setDirtOnRocksFactor(float value) const;
		[[nodiscard]] float dirtOnRocksFactor() const;
		void resetSplatMapMode() const;
		void setSplatMapMode(size_t value) const;
		[[nodiscard]] size_t splatMapMode() const;
		void resetGroundLayout() const;
		void setGroundLayout(std::string layout) const;
		[[nodiscard]] std::string groundLayout() const;
		void resetTerrainBoxTextures() const;

		[[nodiscard]] bool actionInProgress() const
		{
			return m_actionInProgress;
		}

		[[nodiscard]] QuadTree* getQuadrantHit() const;
		void setQuadrantHit(QuadTree* quadTree);
		void setMouseHitPos(godot::Vector3 mouseHitPos);
		void setMouseQuadHitLabelText(std::string text);
		void setMouseQuadHitPosLabelText(std::string text);
		void setMouseQuadSelLabelText(std::string text);
		void setMouseQuadSelPosLabelText(std::string text);

		void setNumQuadrantToSave(size_t num) const;
		void setNumQuadrantToUpload(size_t num, size_t numInMapView) const;
		void setQuadrantsToBlend(std::list<TheWorld_Utils::QuadrantPos> quadrantsToBlend);
		void setNumQuadrantLocked(size_t num) const;
		void getQuadrantsToBlend(std::list<TheWorld_Utils::QuadrantPos>& quadrantsToBlend) const;
		[[nodiscard]] size_t getNumQuadrantsToBlend() const;

		void refreshNumToSaveUpload(size_t& numToSave, size_t& numToUpload, size_t& numToUploadInMapView, size_t& numLocked) const;

		void setMessage(std::string text, bool add = false);
		void setMessage(godot::String text, bool add = false);
		[[nodiscard]] bool mouseInsideEditPanel() const
		{
			return m_innerData->m_mouseInsideEditPanel;
		}

		void addToDelayedBlendQuads(TheWorld_Utils::QuadrantPos pos) const
		{
			addToDelayedBlendQuadsRef(pos);
		}

		void addToDelayedBlendQuadsRef(TheWorld_Utils::QuadrantPos& pos) const
		{
			std::lock_guard<std::recursive_mutex> lock(m_innerData->m_mtxMapQuadToDelayedBlend);
			m_innerData->m_mapQuadToDelayedBlend[pos] = true;
		}

		void removeQuadToDelayedBlend(TheWorld_Utils::QuadrantPos& pos) const
		{
			std::lock_guard<std::recursive_mutex> lock(m_innerData->m_mtxMapQuadToDelayedBlend);
			if (m_innerData->m_mapQuadToDelayedBlend.contains(pos))
				m_innerData->m_mapQuadToDelayedBlend.erase(pos);
		}

		[[nodiscard]] size_t numQuadsToDelayedBlend() const
		{
			std::lock_guard<std::recursive_mutex> lock(m_innerData->m_mtxMapQuadToDelayedBlend);
			return m_innerData->m_mapQuadToDelayedBlend.size();
		}

		// Useless atm
		//TheWorld_Utils::QuadrantPos getFirstQuadToDelayedBlend(void)
		//{
		//	std::lock_guard<std::recursive_mutex> lock(m_mtxMapQuadToDelayedBlend);
		//	return m_mapQuadToDelayedBlend.begin()->first;
		//}

		void addQuadrantsToBlend(std::vector<TheWorld_Utils::QuadrantPos>& quadsToBlend) const
		{
			std::map<TheWorld_Utils::QuadrantPos, bool> _quadsToBlend;
			for (auto& item : quadsToBlend)
				_quadsToBlend[item] = true;
			std::lock_guard<std::recursive_mutex> lock(m_innerData->m_mtxMapQuadrantsToBlend);
			for (auto& item : m_innerData->m_mapQuadrantsToBlend)
				_quadsToBlend[item.first] = true;

			quadsToBlend.clear();
			for (auto& item : _quadsToBlend)
				quadsToBlend.push_back(item.first);
		}

		void addDelayedBlendQuads(std::vector<TheWorld_Utils::QuadrantPos>& quadsToBlend) const
		{
			std::map<TheWorld_Utils::QuadrantPos, bool> _quadsToBlend;
			for (auto& item : quadsToBlend)
				_quadsToBlend[item] = true;
			std::lock_guard<std::recursive_mutex> lock(m_innerData->m_mtxMapQuadToDelayedBlend);
			for (auto& item : m_innerData->m_mapQuadToDelayedBlend)
				_quadsToBlend[item.first] = true;

			quadsToBlend.clear();
			for (auto& item : _quadsToBlend)
				quadsToBlend.push_back(item.first);
		}

		[[nodiscard]] bool isDelayedBlend(TheWorld_Utils::QuadrantPos pos) const
		{
			return isDelayedBlendRef(pos);
		}
			
		bool isDelayedBlendRef(TheWorld_Utils::QuadrantPos& pos) const
		{
			std::lock_guard<std::recursive_mutex> lock(m_innerData->m_mtxMapQuadToDelayedBlend);
			if (m_innerData->m_mapQuadToDelayedBlend.contains(pos))
				return true;
			else
				return false;
		}

		void addQuadToSave(TheWorld_Utils::QuadrantPos& pos, bool manual = true) const
		{
			std::lock_guard<std::recursive_mutex> lock(m_innerData->m_mtxMapQuadToSave);
			if (m_innerData->m_mapQuadToSave.contains(pos))
			{
				if (manual)
					if (!m_innerData->m_mapQuadToSave[pos] == manual)
						m_innerData->m_mapQuadToSave[pos] = manual;
			}
			else
				m_innerData->m_mapQuadToSave[pos] = manual;
		}

		void removeQuadToSave(TheWorld_Utils::QuadrantPos& pos) const
		{
			std::lock_guard<std::recursive_mutex> lock(m_innerData->m_mtxMapQuadToSave);
			if (m_innerData->m_mapQuadToSave.contains(pos))
				m_innerData->m_mapQuadToSave.erase(pos);
		}
		
		bool isQuadToSave(TheWorld_Utils::QuadrantPos& pos, bool& manual) const
		{
			std::lock_guard<std::recursive_mutex> lock(m_innerData->m_mtxMapQuadToSave);
			if (m_innerData->m_mapQuadToSave.contains(pos))
			{
				manual = m_innerData->m_mapQuadToSave[pos];
				return true;
			}
			else
			{
				return false;
			}
		}

		[[nodiscard]] GDN_TheWorld_Globals* Globals(bool useCache = true) const
		{
			if (m_viewer == nullptr)
				return nullptr;
			return m_viewer->Globals();
		}

		[[nodiscard]] godot::Size2 getTerrainScrolledPanelSize() const;
		[[nodiscard]] size_t getNumWorkingThread() const
		{
			size_t maxThreads;
			return m_tp.getNumWorkingThreads(maxThreads);
		}
		void requestedQuit()
		{
			m_requestedThreadExit = true;
		}

		[[nodiscard]] bool terrainDataLocked() const
		{
			return m_terrainDataLocked;
		}
		void terrainDataLocked(bool b)
		{
			m_terrainDataLocked = b;
		}

		void setServerProcGenStatus(TheWorld_Utils::MapManagerProceduralGenerationStatus& s) const;
		void resetServerProcGenStatus() const;
		void waitingForServerGen(bool b) const;
		[[nodiscard]] bool waitingForServerGen() const
		{
			return m_innerData->m_waitingForServerGen;
		}

		void mapMode(bool b);

		[[nodiscard]] bool editingMap() const;
		bool editingMap(TheWorld_Utils::TerrainEdit& terrainEdit) const;
		void editingMap(bool b) const;
		void setEditingMapMouseShape(bool b) const;
		bool getEditedTerrainEditValues(TheWorld_Utils::TerrainEdit& terrainEdit) const;
		void showTerrainPressed(bool b) const;
		void showSeaPressed(bool b) const;
		void showFogPressed(bool b) const;
		void showChunksPressed(bool b) const;
		void showWireframePressed(bool b) const;
		[[nodiscard]] bool showLevelCurves() const
		{
			return m_innerData->m_showLevelCurvesRequired;
		}
		void showLevelCurves(bool b) const
		{
			m_innerData->m_showLevelCurvesRequired = b;
		}

		void holdBlending(bool b, bool force = false)
		{
			if (m_holdBlending != b or force)
			{
				m_holdBlending = b;
				godot::RenderingServer::get_singleton()->global_shader_parameter_set(GLOBAL_SHADER_PARAM_HOLD_BLENDING, m_holdBlending);
			}
		}
		[[nodiscard]] bool holdBlending() const
		{
			return m_holdBlending;
		}

		[[nodiscard]] bool uploadToServerInProgress() const;
		
		void worldQuadrantSelected(const TheWorld_Utils::QuadrantPos& pos) const;
		void worldQuadrantDeselected(const TheWorld_Utils::QuadrantPos& pos) const;

		void addQuadrantOverlayAction(TheWorld_Utils::QuadrantPos pos, enum Overlay::QuadrantOverlayAction quadrantOverlayAction) const
		{
			if (m_overlay != nullptr)
				m_overlay->addQuadrantOverlayAction(pos, quadrantOverlayAction);
		}
		
	private:
		void blendExecution(std::shared_ptr<Quadrant::InternalQuadrantDataLockHolder> lockHolder,
			std::shared_ptr<Quadrant::InternalQuadrantDataLockHolder> northPosLockHolder,
			std::shared_ptr<Quadrant::InternalQuadrantDataLockHolder> southPosLockHolder,
			std::shared_ptr<Quadrant::InternalQuadrantDataLockHolder> westPosLockHolder,
			std::shared_ptr<Quadrant::InternalQuadrantDataLockHolder> eastPosLockHolder,
			std::shared_ptr<Quadrant::InternalQuadrantDataLockHolder> northwestPosLockHolder,
			std::shared_ptr<Quadrant::InternalQuadrantDataLockHolder> northeastPosLockHolder,
			std::shared_ptr<Quadrant::InternalQuadrantDataLockHolder> southwestPosLockHolder,
			std::shared_ptr<Quadrant::InternalQuadrantDataLockHolder> southeastPosLockHolder,
			bool updateUI,
			bool unlockEditingTerrainData,
			bool unlockQuadrants,
			bool saveAndUpload,
			bool overrideBlendingParameters);
		void blendQuadrant(TheWorld_Utils::QuadrantPos pos, std::map<TheWorld_Utils::QuadrantPos, std::shared_ptr<Quadrant::InternalQuadrantDataLockHolder>>& lockedQuadrants, bool lastPhase) const;

	private:
		bool m_initialized;
		bool m_quitting;
		bool m_ready;
		GDN_TheWorld_Viewer* m_viewer = nullptr;
		std::recursive_mutex m_mtxUI;

		map<TheWorld_Utils::WorldModifierPos, std::unique_ptr<TheWorld_Utils::WorldModifier>> m_wms;
		
		bool m_editorUploadInProgress = false;
		bool m_uploadModifiedWorldQuadrantsInProgress = false;
		bool m_actionInProgress;
		bool m_actionStopRequested;
		TimerMs m_actionClock;
		TimerMs m_refreshUI;
		bool m_onGoingElapsedLabel;
		bool m_uploadMapQuadrantOverridesInProgress = false;
		size_t m_completedItems;
		size_t m_elapsedCompleted;
		size_t m_allItems;
		size_t m_lastElapsed;
		bool m_requiredUIAcceptFocus;
		bool m_UIAcceptingFocus;
		bool m_terrainDataLocked = false;

		std::unique_ptr<InnerData> m_innerData;
		Overlay* m_overlay = nullptr;

		bool m_controlNeedResize;
		bool m_scrollPanelsNeedResize;
		
		bool m_infoLabelTextChanged;
		bool m_messageLabelTextChanged = false;

		QuadTree* m_lastQuadTreeSel = nullptr;
		// filler
		//char filler[72];	// 72 OK (73 no) oppure 32 + 1 std::string (sembra che occupi 40 byte)
		// filler
		
		bool m_lastMessageChanged;

		TheWorld_Utils::ThreadPool m_tp;
		bool m_requestedThreadExit = false;

		godot::Vector2 m_size;

		bool m_holdBlending = false;
	};
}

