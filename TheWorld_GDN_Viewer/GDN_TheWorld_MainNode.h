#pragma once

#pragma warning (push, 0)
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/classes/ref.hpp>
#include <godot_cpp/classes/engine.hpp>
#pragma warning (pop)

namespace godot
{
	class GDN_TheWorld_Globals;
	class GDN_TheWorld_Viewer;
	class GDN_Template;

	class GDN_TheWorld_MainNode : public Node
	{
		GDCLASS(GDN_TheWorld_MainNode, Node) // NOLINT(modernize-use-auto): GDCLASS macro argument is a type name

	public:
		GDN_TheWorld_MainNode();
		~GDN_TheWorld_MainNode() override;
		bool init(Node3D* pWorldMainNode, bool isInEditor);
		void preDeinit();
		bool canDeinit();
		void deinit();
		[[nodiscard]] bool initialized() const
		{
			return m_initialized;
		}

		//
		// Godot Standard Functions
		//
		void _ready() override;
		//virtual void _process(double _delta) override;
		//virtual void _input(const Ref<InputEvent>& event) override;

		GDN_TheWorld_Globals* Globals(bool useCache = true);
		GDN_TheWorld_Viewer* Viewer(bool useCache = true);

	protected:
		static void _bind_methods();
		virtual void _notification(int p_what);
		void _init();

	private:
		bool m_initialized = false;
		bool m_quitting = false;
		bool m_ready = false;
		bool m_initInProgress = false;

		// Node cache
		GDN_TheWorld_Globals* m_globals = nullptr;
		GDN_TheWorld_Viewer* m_viewer = nullptr;
	};
}
