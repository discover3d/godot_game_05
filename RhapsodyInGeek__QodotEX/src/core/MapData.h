#ifndef QODOT_MAP_DATA_H
#define QODOT_MAP_DATA_H

namespace qodot
{
	class MapData
	{
	public:
		std::vector<Entity> entities = {};
		std::vector<EntityGeometry> entity_geo = {};
		std::vector<TextureData> textures = {};
		std::vector<WorldspawnLayer> worldspawn_layers = {};

		MapData();
		~MapData();

		int find_worldspawn_layer(int texture_index);
		int find_texture(String name);
		int register_texture(String name);
		void set_texture_size(String name, int width, int height);
		void set_spawn_type_by_classname(String key, EntitySpawnType spawn_type);
		
		std::vector<Entity>& get_entities();
		std::vector<Brush>& get_brushes(int entity_index);
		std::vector<Face>& get_faces(int entity_index, int brush_index);
		std::vector<EntityGeometry>& get_entity_geo();
		std::vector<BrushGeometry>& get_brush_geo(int entity_index);
		std::vector<FaceGeometry>& get_face_geo(int entity_index, int brush_index);
		std::vector<TextureData>& get_textures();

		void reset();
	};
}

#endif // !QODOT_MAPDATA_H