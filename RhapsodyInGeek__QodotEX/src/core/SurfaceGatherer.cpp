#include "Qodot.h"

using namespace qodot;

SurfaceGatherer::SurfaceGatherer(MapData _map_data) {
	map_data = _map_data;
}

SurfaceGatherer::~SurfaceGatherer() {}

void SurfaceGatherer::run() {
	out_surfaces.clear();
	int index_offset = 0;
	int surface_index = -1;

	if (split_type == SurfaceSplitType::NONE)
		add_surface();

	std::vector<Entity>& entities = map_data.get_entities();
	for (int e = 0; e < entities.size(); e++) {
		if (filter_entity(e))
			continue;

		if (split_type == SurfaceSplitType::ENTITY) {
			if (entities[e].spawn_type == EntitySpawnType::MERGE_WORLDSPAWN) {
				add_surface();
				surface_index = 0;
				index_offset = out_surfaces[surface_index].vertices.size();
			}
			else {
				surface_index = add_surface();
				index_offset = out_surfaces[surface_index].vertices.size();
			}
		}

		std::vector<BrushGeometry>& brush_geo = map_data.get_brush_geo(e);
		for (int b = 0; b < brush_geo.size(); b++) {
			if (split_type == SurfaceSplitType::BRUSH) {
				surface_index = add_surface();
				index_offset = 0;
			}

			std::vector<FaceGeometry>& face_geos = map_data.get_face_geo(e, b);
			for (int f = 0; f < face_geos.size(); f++) {
				if (filter_face(e, b, f))
					continue;

				FaceGeometry& face_geo = face_geos[f];

				std::vector<FaceVertex>& vertices = face_geo.vertices;
				for (int v = 0; v < vertices.size(); v++) {
					if (entities[e].spawn_type == EntitySpawnType::ENTITY || entities[e].spawn_type == EntitySpawnType::GROUP)
						vertices[v].vertex -= entities[e].center;

					if (filter_brush(e, b))
						continue;

					out_surfaces[surface_index].vertices.push_back(vertices[v]);
				}

				for (int i = 0; i < (face_geo.vertices.size() - 2) * 3; i++)
					out_surfaces[surface_index].indices.push_back(face_geo.indices[i] + index_offset);

				index_offset += face_geo.vertices.size();
			}
		}
	}
}

void SurfaceGatherer::set_texture_filter(String texture_name) {
	texture_filter_index = map_data.find_texture(texture_name);
}

void SurfaceGatherer::set_brush_filter_texture(String texture_name) {
	brush_filter_texture_index = map_data.find_texture(texture_name);
}

void SurfaceGatherer::set_face_filter_texture(String texture_name) {
	face_filter_texture_index = map_data.find_texture(texture_name);
}

bool SurfaceGatherer::filter_entity(int entity_index) {
	return entity_filter_index != -1 && entity_index != entity_filter_index;
}

bool SurfaceGatherer::filter_brush(int entity_index, int brush_index)
{
	std::vector<Face>& faces = map_data.get_faces(entity_index, brush_index);
	if (brush_filter_texture_index != -1) {
		bool fullyTextured = true;
		for (int f = 0; f < faces.size(); f++) {
			if (faces[f].texture_index != brush_filter_texture_index) {
				fullyTextured = false;
				break;
			}
		}
		if (fullyTextured)
			return true;
	}

	for (int f = 0; f < faces.size(); f++) {
		for (int l = 0; l < map_data.worldspawn_layers.size(); l++) {
			if (faces[f].texture_index == map_data.worldspawn_layers[l].texture_index)
				return filter_worldspawn_layers;
		}
	}

	return false;
}

bool SurfaceGatherer::filter_face(int entity_index, int brush_index, int faceIdx)
{
	std::vector<Face>& faces = map_data.get_faces(entity_index, brush_index);
	std::vector<FaceGeometry>& face_geos = map_data.get_face_geo(entity_index, brush_index);
	if (face_geos[faceIdx].vertices.size() < 3)
		return true;

	// Omit faces textured with skip.
	if (face_filter_texture_index != -1 && faces[faceIdx].texture_index == face_filter_texture_index)
		return true;

	// Omit filtered texture indices.
	if (texture_filter_index != -1 && faces[faceIdx].texture_index != texture_filter_index)
		return true;

	return false;
}

int SurfaceGatherer::add_surface() {
	out_surfaces.push_back(FaceGeometry());
	return out_surfaces.size() - 1;
}

void SurfaceGatherer::reset_params() {
	split_type = SurfaceSplitType::NONE;
	entity_filter_index = -1;
	texture_filter_index = -1;
	brush_filter_texture_index = -1;
	face_filter_texture_index = -1;
	filter_worldspawn_layers = true;
}