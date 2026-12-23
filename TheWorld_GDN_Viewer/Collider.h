#pragma once

#pragma warning (push, 0)
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/variant/basis.hpp>
#pragma warning (pop)

namespace godot
{
	class QuadTree;

	class Collider
	{
	public:
		Collider(QuadTree* quadTree);
		~Collider();

		void init(Node* attachedNode, uint32_t layer, uint32_t mask);
		void deinit();

		void enterWorld();
		void exitWorld();
		void enable();
		void disable();
		[[nodiscard]] bool colliderEnabled() const;
		bool setData(bool hiResData);
		void updateTransform(float gridStepInWU);
		void onGlobalTransformChanged();
		void onCameraTransformChanged() const;
		void setTransform(Transform3D t) const;
		Transform3D getTransform() const;
		[[nodiscard]] bool hasData() const
		{
			if (m_initialized && m_hasData)
				return true;
			else
				return false;
		}
		[[nodiscard]] bool hasHiResData() const
		{
			if (m_initialized && m_hasData && m_hasHiResData)
				return true;
			else
				return false;
		}
		[[nodiscard]] bool initialized() const
		{
			return m_initialized;
		}
		[[nodiscard]] bool worldEntered() const
		{
			return m_worldEntered;
		}

	private:
		[[nodiscard]] inline float getColliderAltitude() const;

	private:
		bool m_initialized;
		bool m_worldEntered = false;
		bool m_hasData = false;
		bool m_colliderEnabled = false;
		bool m_hasHiResData = false;
		QuadTree* m_quadTree;
		RID m_shapeRID;
		int32_t m_shapeIdx = -1;
		RID m_bodyRID;
		Transform3D m_colliderTransform;
		//Transform3D m_cameraGlobalTranform;
		float m_lastGridStepInWUUsed = 0.0f;
	};
}
