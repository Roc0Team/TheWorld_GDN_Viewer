#pragma 

#pragma warning(push, 0)
#include <godot_cpp/classes/ref.hpp>
#include <godot_cpp/classes/mesh.hpp>
#pragma warning(pop)

#include <vector>

namespace godot
{
	class GDN_TheWorld_Viewer;

	class MeshCache
	{
	public:
#define SEAM_LEFT			1
#define SEAM_RIGHT			2
#define SEAM_BOTTOM			4
#define SEAM_TOP			8
#define SEAM_CONFIG_COUNT	16

		// _lodMesh[lod] ==> Mesh*
		typedef std::vector<Ref<Mesh>> _lodMesh;
		// _meshCache[seams] ==> _lodMesh		_meshCache[seams][lod] ==> Mesh*
		typedef std::vector<_lodMesh> _meshCache;

		MeshCache(GDN_TheWorld_Viewer* viewer);
		~MeshCache();
		
		void initCache(int numVerticesPerChuckSide, int numLods);
		[[nodiscard]] Mesh* getMesh(int seams, int lod) const;

		static Ref<Mesh> makeNewFlatChunk(int numVerticesPerChuckSide, int seams, float strideInWUs);

	private:
		void resetCache();

	private:
		_meshCache m_meshCache;
		GDN_TheWorld_Viewer* m_viewer;
	};

}