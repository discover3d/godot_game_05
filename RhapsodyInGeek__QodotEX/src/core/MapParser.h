#ifndef QODOT_MAP_PARSER_H
#define QODOT_MAP_PARSER_H

namespace qodot
{
	enum ParseScope {
		FILE,
		COMMENT,
		ENTITY,
		PROPERTY_VALUE,
		BRUSH,
		PLANE_0,
		PLANE_1,
		PLANE_2,
		TEXTURE,
		U,
		V,
		VALVE_U,
		VALVE_V,
		ROT,
		U_SCALE,
		V_SCALE
	};

	class MapParser
	{
		ParseScope scope;
		List<String> custom_split(String s);
	private:
		String prop_key = "";
		String current_property = "";
		bool valve_uvs = false;
		int component_index = 0;
		Entity current_entity;
		Brush current_brush;
		Face current_face;

		void parse_token(String token);
		void commit_entity();
		void commit_brush();
		void commit_face();
	public:
		MapData map_data;

		MapParser(MapData _map_data = MapData());
		~MapParser();
		bool load(String filename);
	};
}

#endif // !QODOT_MAP_PARSER_H