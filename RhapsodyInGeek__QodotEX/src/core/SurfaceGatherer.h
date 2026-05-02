#ifndef QODOT_SURFACE_GATHERER_H
#define QODOT_SURFACE_GATHERER_H

namespace qodot
{
	enum SurfaceSplitType {
		NONE,
		ENTITY,
		BRUSH
	};

	class SurfaceGatherer
	{
	private:
		bool filter_entity(int entityIdx);
		bool filter_brush(int entityIdx, int brushIdx);
		bool filter_face(int entityIdx, int brushIdx, int faceIdx);
		int add_surface();
	public:
		std::vector<FaceGeometry> out_surfaces = {};
		MapData map_data;

		SurfaceSplitType split_type = SurfaceSplitType::NONE;
		int entity_filter_index = -1;
		int texture_filter_index = -1;
		int brush_filter_texture_index;
		int face_filter_texture_index;
		bool filter_worldspawn_layers;

		SurfaceGatherer(MapData _map_data = MapData());
		~SurfaceGatherer();
		void run();
		void set_texture_filter(String texture_name);
		void set_brush_filter_texture(String texture_name);
		void set_face_filter_texture(String textureName);
		void reset_params();
	};
}

#endif // !QODOT_SURFACE_GATHERER_H