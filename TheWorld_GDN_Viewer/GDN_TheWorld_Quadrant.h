#pragma once

#pragma warning (push, 0)
#include <godot_cpp/classes/node3d.hpp>
#pragma warning (pop)

namespace godot
{
	class QuadTree;

	//class GDN_Collider_MeshInstance : public MeshInstance
	//{
	//	GODOT_CLASS(GDN_Collider_MeshInstance, MeshInstance)

	//public:
	//	GDN_Collider_MeshInstance();
	//	~GDN_Collider_MeshInstance();
	//	void init(void);
	//	void deinit(void);

	//	static void _register_methods();

	//	//
	//	// Godot Standard Functions
	//	//
	//	void _init(void); // our initializer called by Godot
	//	void _ready(void);
	//	void _process(float _delta);
	//	void _input(const Ref<InputEvent> event);

	//private:
	//	bool m_initialized;
	//};

	class GDN_TheWorld_Quadrant : public Node3D
	{
		GDCLASS(GDN_TheWorld_Quadrant, Node3D) // NOLINT(modernize-use-auto): GDCLASS macro argument is a type name

	protected:
		static void _bind_methods();
		void _notification(int p_what);
		void _init();

	public:
		GDN_TheWorld_Quadrant();
		~GDN_TheWorld_Quadrant() override;
		
		void init(QuadTree* quadTree, GDN_TheWorld_Viewer* viewer);
		void deinit();
		void setColliderTransform(Transform3D t) const;
		Transform3D getColliderTransform() const;
		//void setDebugColliderMeshTransform(Transform t);
		//Transform getDebugColliderMeshTransform(void);
		//void showDebugColliderMesh(bool show = true);
		void onGlobalTransformChanged();

		//
		// Godot Standard Functions
		//
		void _ready() override;
		void _process(double _delta) override;
		void _physics_process(double _delta) override;
		void _input(const Ref<InputEvent>& event) override;

	private:
		//void createDebugColliderMeshInstance(void);

	private:
		bool m_quitting = false;
		bool m_ready = false;
		GDN_TheWorld_Viewer* m_viewer = nullptr;
		QuadTree* m_quadTree = nullptr;
		bool m_processInProgress = false;
		bool m_deinitInProgress = false;
		//GDN_Collider_MeshInstance* m_colliderMeshInstance = nullptr;
		Transform3D m_lastCameraTransform;
		bool m_initialized = false;
	};
}

