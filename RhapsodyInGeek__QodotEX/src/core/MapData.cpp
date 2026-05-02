#include "Qodot.h"

using namespace qodot;

MapData::MapData() {}
MapData::~MapData() {}

int MapData::find_worldspawn_layer(int texture_index) {
	for (int i = 0; i < worldspawn_layers.size(); i++) {
		if (worldspawn_layers[i].texture_index == texture_index)
			return i;
	}
	return -1;
}

int MapData::find_texture(String name) {
	for (int i = 0; i < textures.size(); i++) {
		if (textures[i].name == name)
			return i;
	}
	return -1;
}

int MapData::register_texture(String name) {
	int found_index = find_texture(name);
	if (found_index != -1)
		return found_index;

	textures.push_back(TextureData(name));
	return textures.size() - 1;
}

void MapData::set_texture_size(String name, int width, int height) {
	int index = find_texture(name);
	if (index == -1)
		return;

	textures[index] = TextureData(name, width, height);
}

void MapData::set_spawn_type_by_classname(String key, EntitySpawnType spawn_type) {
	for (int i = 0; i < entities.size(); i++) {
		if (entities[i].properties.has("classname") && entities[i].properties["classname"] == key)
			entities[i].spawn_type = spawn_type;
	}
}

std::vector<Entity>& MapData::get_entities() {
	return entities;
}

std::vector<Brush>& MapData::get_brushes(int entity_index) {
	return entities[entity_index].brushes;
}

std::vector<Face>& MapData::get_faces(int entity_index, int brush_index) {
	return entities[entity_index].brushes[brush_index].faces;
}

std::vector<EntityGeometry>& MapData::get_entity_geo() {
	return entity_geo;
}

std::vector<BrushGeometry>& MapData::get_brush_geo(int entity_index) {
	return entity_geo[entity_index].brushes;
}

std::vector<FaceGeometry>& MapData::get_face_geo(int entity_index, int brush_index) {
	return entity_geo[entity_index].brushes[brush_index].faces;
}

std::vector<TextureData>& MapData::get_textures() {
	return textures;
}

void MapData::reset() {
	entities.clear();
	entity_geo.clear();
	textures.clear();
	worldspawn_layers.clear();
}