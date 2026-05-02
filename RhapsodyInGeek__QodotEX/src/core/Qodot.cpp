#include "Qodot.h"
#include <godot_cpp/classes/mesh.hpp>

using namespace qodot;

Qodot::Qodot() {
	reset();
}

Qodot::~Qodot() {}

void Qodot::reset() {
	map_data = MapData();
	map_parser = MapParser(map_data);
	geo_generator = GeoGenerator(map_data);
	surface_gatherer = SurfaceGatherer(map_data);
}

void Qodot::load_map(String filename) {
	map_parser.load(filename);
}

TypedArray<String> Qodot::get_texture_list() {
	int texture_count = map_data.textures.size();
	TypedArray<String> out_tex = TypedArray<String>();
	out_tex.resize(texture_count);
	for (int i = 0; i < texture_count; i++)
		out_tex[i] = map_data.textures[i].name;
	return out_tex;
}

void Qodot::set_entity_definitions(Dictionary entity_defs) {
	TypedArray<String> keys = entity_defs.keys();
	Array vals = entity_defs.values();

	for (int i = 0; i < entity_defs.size(); i++) {
		Dictionary val_dict = (Dictionary)vals[i];
		String key = keys[i];
		int val = val_dict.get("spawn_type", (int)EntitySpawnType::ENTITY);
		map_data.set_spawn_type_by_classname(key, (EntitySpawnType)val);
	}
}

void Qodot::set_worldspawn_layers(Array worldspawn_layers) {
	for (int i = 0; i < worldspawn_layers.size(); i++) {
		Object* layer = (Object*)worldspawn_layers[i];
		bool buildVisuals = bool(layer->get("build_visuals"));
		String texture = layer->get("texture") ? String(layer->get("texture")) : "NONE";
		map_data.worldspawn_layers.push_back(WorldspawnLayer(map_data.find_texture(texture), buildVisuals));
	}
}

void Qodot::generate_geometry(Dictionary texture_dict) {
	TypedArray<String> keys = texture_dict.keys();
	for (int i = 0; i < keys.size(); i++) {
		Vector2 val = (Vector2)texture_dict[keys[i]];
		map_data.set_texture_size(keys[i], (int)val.x, (int)val.y);
	}
	geo_generator.run();
}

TypedArray<Dictionary> Qodot::get_worldspawn_layer_dicts() {
	TypedArray<Dictionary> worldspawn_layer_dicts = TypedArray<Dictionary>();

	if (map_data.entities.size() <= 0)
		return worldspawn_layer_dicts;

	Entity& worldspawn_ent = map_data.get_entities()[0];

	for (int l = 0; l < map_data.worldspawn_layers.size(); l++) {
		Dictionary layer_dict = Dictionary();
		WorldspawnLayer layer = map_data.worldspawn_layers[l];
		TextureData texture_data = map_data.textures[layer.texture_index];

		layer_dict["texture"] = texture_data.name;

		TypedArray<int> brush_indices = TypedArray<int>();
		std::vector<Brush>& brushes = worldspawn_ent.brushes;
		for (int b = 0; b < brushes.size(); b++) {
			bool is_layer_brush = false;
			std::vector<Face>& faces = brushes[b].faces;
			for (int f = 0; f < faces.size(); f++) {
				if (faces[f].texture_index == layer.texture_index) {
					is_layer_brush = true;
					break;
				}
			}
			if (is_layer_brush)
				brush_indices.push_back(b);
		}
		layer_dict["brush_indices"] = brush_indices;
		worldspawn_layer_dicts.push_back(layer_dict);
	}
	return worldspawn_layer_dicts;
}

TypedArray<Dictionary> Qodot::get_entity_dicts() {
	TypedArray<Dictionary> ent_dicts = TypedArray<Dictionary>();

	std::vector<Entity>& entities = map_data.get_entities();
	for (int e = 0; e < entities.size(); e++) {
		Dictionary dict = Dictionary();
		dict["brush_count"] = (int)entities[e].brushes.size();

		TypedArray<int> brush_indices = TypedArray<int>();
		std::vector<Brush>& brushes = map_data.get_brushes(e);
		for (int b = 0; b < brushes.size(); b++) {
			bool is_wsl_brush = false;
			std::vector<Face>& faces = map_data.get_faces(e, b);
			for (int f = 0; f < faces.size(); f++) {
				if (map_data.find_worldspawn_layer(faces[f].texture_index) != -1) {
					is_wsl_brush = true;
					break;
				}
			}
			if (!is_wsl_brush)
				brush_indices.push_back(b);
		}
		dict["brush_indices"] = brush_indices;
		dict["center"] = Vector3(entities[e].center.y, entities[e].center.z, entities[e].center.x);
		dict["properties"] = entities[e].properties;

		ent_dicts.push_back(dict);
	}
	return ent_dicts;
}

void Qodot::gather_texture_surfaces(String texture_name, String brush_filter_texture, String face_filter_texture) {
	gather_texture_surfaces_internal(texture_name, brush_filter_texture, face_filter_texture, true);
}

void Qodot::gather_worldspawn_layer_surfaces(String texture_name, String brush_filter_texture, String face_filter_texture) {
	gather_texture_surfaces_internal(texture_name, brush_filter_texture, face_filter_texture, false);
}

void Qodot::gather_texture_surfaces_internal(String texture_name, String brush_filter_texture, String face_filter_texture, bool filter_layers) {
	surface_gatherer.reset_params();
	surface_gatherer.split_type = SurfaceSplitType::ENTITY;
	surface_gatherer.set_texture_filter(texture_name);
	surface_gatherer.set_brush_filter_texture(brush_filter_texture);
	surface_gatherer.set_face_filter_texture(face_filter_texture);
	surface_gatherer.filter_worldspawn_layers = filter_layers;

	surface_gatherer.run();
}

void Qodot::gather_entity_convex_collision_surfaces(int entity_index) {
	gather_convex_collision_surfaces(entity_index, true);
}

void Qodot::gather_entity_concave_collision_surfaces(int entity_index) {
	gather_concave_collision_surfaces(entity_index, true);
}

void Qodot::gather_worldspawn_layer_collision_surfaces(int entity_index) {
	gather_convex_collision_surfaces(entity_index, false);
}

void Qodot::gather_convex_collision_surfaces(int entity_index, bool filter_layers) {
	surface_gatherer.reset_params();
	surface_gatherer.split_type = SurfaceSplitType::BRUSH;
	surface_gatherer.entity_filter_index = entity_index;
	surface_gatherer.filter_worldspawn_layers = filter_layers;

	surface_gatherer.run();
}

void Qodot::gather_concave_collision_surfaces(int entity_index, bool filter_layers) {
	surface_gatherer.reset_params();
	surface_gatherer.split_type = SurfaceSplitType::NONE;
	surface_gatherer.entity_filter_index = entity_index;
	surface_gatherer.filter_worldspawn_layers = filter_layers;

	surface_gatherer.run();
}

Array Qodot::fetch_surfaces(float inverse_scale_factor) {
	std::vector<FaceGeometry>& surfaces = surface_gatherer.out_surfaces;
	Array surfaces_array = Array();

	for (int s = 0; s < surfaces.size(); s++) {
		if (surfaces[s].vertices.size() == 0) {
			surfaces_array.push_back(Variant());
			continue;
		}

		std::vector<FaceVertex>& surface_vertices = surfaces[s].vertices;
		//std::vector<int> indexSpan = CollectionsMarshal.AsSpan(surfaces[s].indices);

		TypedArray<Vector3> vertices, normals;
		vertices.resize(surface_vertices.size());
		normals.resize(surface_vertices.size());
		TypedArray<float> tangents;
		tangents.resize(surface_vertices.size() * 4);
		TypedArray<Vector2> uvs;
		uvs.resize(surface_vertices.size());

		for (int i = 0; i < surface_vertices.size(); i++) {
			FaceVertex& v = surface_vertices[i];
			vertices[i] = Vector3(v.vertex.y, v.vertex.z, v.vertex.x) / inverse_scale_factor;
			normals[i] = Vector3(v.normal.y, v.normal.z, v.normal.x);
			tangents[(i * 4)] = v.tangent.y;
			tangents[(i * 4) + 1] = v.tangent.z;
			tangents[(i * 4) + 2] = v.tangent.x;
			tangents[(i * 4) + 3] = v.tangent.w;
			uvs[i] = Vector2(v.uv.x, v.uv.y);
		}

		TypedArray<int> indices;
		indices.resize(surfaces[s].indices.size());
		for (int i = 0; i < surfaces[s].indices.size(); i++)
			indices[i] = surfaces[s].indices[i];

		Array brush_array = Array();
		brush_array.resize((int64_t)Mesh::ArrayType::ARRAY_MAX);
		brush_array[(int)Mesh::ArrayType::ARRAY_VERTEX] = vertices;
		brush_array[(int)Mesh::ArrayType::ARRAY_NORMAL] = normals;
		brush_array[(int)Mesh::ArrayType::ARRAY_TANGENT] = tangents;
		brush_array[(int)Mesh::ArrayType::ARRAY_TEX_UV] = uvs;
		brush_array[(int)Mesh::ArrayType::ARRAY_INDEX] = indices;

		surfaces_array.push_back(brush_array);
	}

	return surfaces_array;
}