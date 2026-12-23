#pragma once

#pragma warning(push, 0)
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/mesh_instance3d.hpp>
#include <godot_cpp/classes/immediate_mesh.hpp>
#include <godot_cpp/classes/standard_material3d.hpp>
#include <godot_cpp/classes/cylinder_mesh.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/label3d.hpp>
#include <godot_cpp/classes/camera3d.hpp>
#include <godot_cpp/classes/sub_viewport.hpp>
#include <godot_cpp/classes/viewport_texture.hpp>
#include <godot_cpp/classes/shader_material.hpp>
#include <godot_cpp/classes/array_mesh.hpp>
#include <godot_cpp/classes/orm_material3d.hpp>
#include <godot_cpp/templates/vector.hpp>
#pragma warning(pop)

#include <map>
#include <memory>
#include <thread>

namespace godot
{
	class GDN_TheWorld_Viewer;

	class GDN_TheWorld_ShaderTexture
	{
	public:
		GDN_TheWorld_ShaderTexture();
		~GDN_TheWorld_ShaderTexture();

		void init(Node* parent, godot::Vector2i size, std::string shaderPath);
		void deinit();
		[[nodiscard]] godot::Ref<godot::ViewportTexture> getTexture() const;
		godot::Ref<godot::ShaderMaterial> getMaterial();

	private:
		godot::SubViewport* m_subviewport = nullptr;
		godot::Ref<godot::ShaderMaterial> m_mat;
	};

	class GDN_TheWorld_Gizmo3d : public godot::Node3D
	{
		GDCLASS(GDN_TheWorld_Gizmo3d, Node3D) // NOLINT(modernize-use-auto): GDCLASS macro argument is a type name

	public:
		GDN_TheWorld_Gizmo3d();
		~GDN_TheWorld_Gizmo3d() override;

		static void _bind_methods();

		void _ready() override;
		void _process(double _delta) override;

		void set_viewer(GDN_TheWorld_Viewer* viewer)
		{
			m_viewer = viewer;
		}
		void set_camera(godot::Camera3D* camera)
		{
			m_camera = camera;
		}

	private:
		godot::Basis m_localTransformBasis;

		godot::MeshInstance3D* m_xAzisMesh = nullptr;
		godot::MeshInstance3D* m_xAxisArrowheadMesh = nullptr;
		godot::Vector3 m_xAxisLabelPosIn3d;
		//godot::Label3D* m_xAxisLabel3d = nullptr;
		godot::Label* m_xAxisLabel2d = nullptr;

		godot::MeshInstance3D* m_yAzisMesh = nullptr;
		godot::MeshInstance3D* m_yAxisArrowheadMesh = nullptr;
		godot::Vector3 m_yAxisLabelPosIn3d;
		//godot::Label3D* m_yAxisLabel3d = nullptr;
		godot::Label* m_yAxisLabel2d = nullptr;

		godot::MeshInstance3D* m_zAzisMesh = nullptr;
		godot::MeshInstance3D* m_zAxisArrowheadMesh = nullptr;
		godot::Vector3 m_zAxisLabelPosIn3d;
		//godot::Label3D* m_zAxisLabel3d = nullptr;
		godot::Label* m_zAxisLabel2d = nullptr;

		//godot::MeshInstance3D* m_normalMesh = nullptr;
		//godot::MeshInstance3D* m_normalArrowheadMesh = nullptr;

		float m_arrowRadius = 1;
		float m_arrowheadRadiusMultiplier = 2.5f;
		float m_arrowSize = 30;
		float m_arrowheadSize = 10;

		GDN_TheWorld_Viewer* m_viewer = nullptr;
		godot::Camera3D* m_camera = nullptr;
	};

	// Thanks to lokimckay: https://github.com/godotengine/godot-docs/issues/5901#issuecomment-1172923676
	// and JonathanDotCel https://github.com/godotengine/godot-docs/issues/5901#issuecomment-1742096560
	// C++ conversion
	class GDN_TheWorld_Drawer : public godot::MeshInstance3D
	{
		GDCLASS(GDN_TheWorld_Drawer, MeshInstance3D) // NOLINT(modernize-use-auto): GDCLASS macro argument is a type name

	public:
		class Drawing
		{
		public:
			Drawing();
			~Drawing();

			enum class DrawingType
			{
				not_set = -1
				, line = 0
				, sphere = 1
				, label2d = 2
			};
			enum class LabelPos
			{
				not_set = -1
				, start = 0
				, center = 1
				, end = 2
			};

			enum DrawingType drawingType = DrawingType::not_set;
			godot::Vector3 start;
			godot::Vector3 end;
			float radius = -1;
			godot::Color color;
			bool label_3d = false;
			bool label_2d = false;
			godot::Label3D* label3d = nullptr;
			float label3dOffset = -1;
			godot::Label* label2d = nullptr;
			godot::Vector2i label2dOffset;
			enum LabelPos labelPos = LabelPos::not_set;
			std::string labelText;
		};

	public:
		GDN_TheWorld_Drawer();
		~GDN_TheWorld_Drawer() override;

		static void _bind_methods();

		void _ready() override;
		void _process(double _delta) override;

		int32_t addLine(godot::Vector3 start, godot::Vector3 end, std::string labelText = "@", bool label3d = true, bool label2d = false, enum Drawing::LabelPos labelPos = Drawing::LabelPos::not_set, float label3dOffset = -1, godot::Vector2i label2dOffset = godot::Vector2i(0, 0), godot::Color c = godot::Color(0.0f, 0.0f, 0.0f, 0.0f));
		void updateLine(int32_t idx, godot::Vector3 start, godot::Vector3 end, std::string labelText = "@", enum Drawing::LabelPos labelPos = Drawing::LabelPos::not_set, float label3dOffset = -1, godot::Vector2i label2dOffset = godot::Vector2i(0, 0), godot::Color c = godot::Color(0.0f, 0.0f, 0.0f, 0.0f));
		
		int32_t addSphere(godot::Vector3 center, float radius = -1, godot::Color c = godot::Color(0.0f, 0.0f, 0.0f, 0.0f));
		void updateSphere(int32_t idx, godot::Vector3 center, float radius = -1, godot::Color c = godot::Color(0.0f, 0.0f, 0.0f, 0.0f));
		
		int32_t addLabel2d(godot::Vector3 pos, godot::Vector2i offset, std::string labelText = "@", godot::Color c = godot::Color(0.0f, 0.0f, 0.0f, 0.0f));
		void updateLabel2d(int32_t idx, godot::Vector3 pos, std::string labelText = "@", godot::Color c = godot::Color(0.0f, 0.0f, 0.0f, 0.0f));

		void set_camera(godot::Camera3D* camera, GDN_TheWorld_Viewer* viewer)
		{
			m_camera = camera;
			m_viewer = viewer;
 		}

		void removeDrawing(int32_t idx);

	private:
		void clearDrawings() const;
		void drawLine(godot::Vector3 start, godot::Vector3 end, godot::Color c = godot::Color(0.0f, 0.0f, 0.0f, 1.0f)) const;
		void drawSphere(godot::Vector3 center, float radius, godot::Color c = godot::Color(0.0f, 0.0f, 0.0f, 1.0f)) const;

	private:
		GDN_TheWorld_Viewer* m_viewer = nullptr;
		godot::Ref<godot::ImmediateMesh> m_mesh;
		godot::Ref<godot::StandardMaterial3D> m_mat;
		int32_t m_firstAvailableIdx = 0;
		std::map<int32_t, std::unique_ptr<Drawing>> m_drawings;
		godot::Camera3D* m_camera = nullptr;
	};

	class SegmentLine3D : public godot::MeshInstance3D
	{
		GDCLASS(SegmentLine3D, MeshInstance3D); // NOLINT(modernize-use-auto): GDCLASS macro argument is a type name

	private:
		godot::Ref<godot::ImmediateMesh> imm_mesh;
		godot::Ref<godot::ORMMaterial3D> material;
		godot::Vector<godot::Vector3> points;

	protected:
		static void _bind_methods();

	public:
		SegmentLine3D();
		~SegmentLine3D() override;

		void _ready() override;

		// Metodi per gestire la sequenza di segmenti
		void set_points(const godot::Vector<godot::Vector3>& p_points);
		void add_point(const godot::Vector3& p_point);
		void clear_points();
		void redraw() const;
	};

	// WARNING: This class is a work in progress and may not be fully functional yet. Use with caution.
	class DynamicTrail3D : public godot::MeshInstance3D
	{
		GDCLASS(DynamicTrail3D, godot::MeshInstance3D); // NOLINT(modernize-use-auto): GDCLASS macro argument is a type name

	private:
		godot::Ref<godot::ArrayMesh> array_mesh;
		godot::Ref<godot::StandardMaterial3D> material;
		godot::Vector<godot::Vector3> points;

		float thickness = 0.2f; // Spessore configurabile

	protected:
		static void _bind_methods();

	public:
		DynamicTrail3D();
		~DynamicTrail3D() override;

		void _ready() override;
		void _process(double delta) override;

		// API per manipolare i punti ad ogni frame
		void add_segment_point(const godot::Vector3& p_point);
		void clear_segments();

		// Configurazioni
		void set_thickness(float p_thickness);
		float get_thickness() const;

		void rebuild_mesh() const;
	};

	// WARNING: This class is a work in progress and may not be fully functional yet. Use with caution.
	class DynamicTube3D : public MeshInstance3D
	{
		GDCLASS(DynamicTube3D, MeshInstance3D); // NOLINT(modernize-use-auto): GDCLASS macro argument is a type name

	public:
		enum TrailMode
		{
			MODE_INFINITE = 0, // I segmenti rimangono per sempre
			MODE_TIMED = 1     // I segmenti svaniscono dopo un timeout
		};

	private:
		struct TrailPoint
		{
			Vector3 position;
			double time_created;
		};

		Ref<ArrayMesh> array_mesh;
		Ref<StandardMaterial3D> material;

		Vector<TrailPoint> points; // Usiamo la struct per tracciare il tempo

		TrailMode mode = MODE_TIMED;
		float thickness = 0.2f;
		int tube_sides = 8;
		float lifetime = 2.0f; // Tempo di vita dei segmenti in secondi (usato in MODE_TIMED)

		double time_accumulator = 0.0;

	protected:
		static void _bind_methods();

	public:
		DynamicTube3D();
		~DynamicTube3D() override;

		void _ready() override;
		void _process(double delta) override;

		// API per aggiungere punti
		void add_segment_point(const Vector3& p_point);
		void clear_segments();

		// Configurazione Proprietà
		void set_mode(TrailMode p_mode);
		TrailMode get_mode() const;

		void set_thickness(float p_thickness);
		float get_thickness() const;

		void set_tube_sides(int p_sides);
		int get_tube_sides() const;

		void set_lifetime(float p_lifetime);
		float get_lifetime() const;

		void set_color(const Color& p_color) const
		{
			material->set_albedo(p_color);
		}

		void rebuild_mesh() const;
	};
}	// namespace godot

VARIANT_ENUM_CAST(DynamicTube3D::TrailMode); // Permette l'uso dell'enum nell'Isp
