#ifndef QODOT_H
#define QODOT_H

#include <vector>
#include <span>

#include <godot_cpp/godot.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/math.hpp>
#include <godot_cpp/classes/ref_counted.hpp>

using namespace godot;

#include "QodotTypes.h"
#include "MapData.h"
#include "MapParser.h"
#include "GeoGenerator.h"
#include "SurfaceGatherer.h"

class Qodot : public RefCounted
{
private:
	void gather_texture_surfaces_internal(String tex_name, String brush_filter_tex, String face_filter_tex, bool filter_layers);
	void gather_convex_collision_surfaces(int entity_index, bool filter_layers);
	void gather_concave_collision_surfaces(int entity_index, bool filter_layers);
public:
	qodot::MapData map_data;
	qodot::MapParser map_parser;
	qodot::GeoGenerator geo_generator;
	qodot::SurfaceGatherer surface_gatherer;

	Qodot();
	~Qodot();

	void reset();
	void load_map(String filename);

	TypedArray<String> get_texture_list();
	void set_entity_definitions(Dictionary entity_defs);
	void set_worldspawn_layers(Array worldspawn_layers);

	void generate_geometry(Dictionary texture_dict);

	TypedArray<Dictionary> get_worldspawn_layer_dicts();
	TypedArray<Dictionary> get_entity_dicts();

	void gather_texture_surfaces(String tex_name, String brush_filter_tex, String face_filter_tex);
	void gather_worldspawn_layer_surfaces(String tex_name, String brush_filter_tex, String face_filter_tex);
	void gather_entity_convex_collision_surfaces(int entity_index);
	void gather_entity_concave_collision_surfaces(int entity_index);
	void gather_worldspawn_layer_collision_surfaces(int entity_index);
	Array fetch_surfaces(float inverse_scale_factor);
};

#include "../resources/game_definitions/QodotFGDHeaders.h"
#include "../resources/game_definitions/TrenchBroomHeaders.h"
#include "../resources/QodotResources.h"
#include "../import_plugins/QuakeImportPlugins.h"
#include "../util/QodotUtils.h"
#include "../QodotMap.h"
#include "../QodotPlugin.h"

#endif // !QODOT_H
