#include "Qodot.h"
#include <algorithm>

using namespace qodot;

GeoGenerator::GeoGenerator(MapData _map_data) {
	map_data = _map_data;
}

GeoGenerator::~GeoGenerator() {}

void GeoGenerator::run() {
	std::vector<Entity>& entities = map_data.get_entities();
	
	// Resize vectors.
	map_data.entity_geo.reserve(map_data.entities.size());
	for (int i = 0; i < map_data.entity_geo.size(); i++)
		map_data.entity_geo.push_back(EntityGeometry());

	std::vector<EntityGeometry>& entity_geo = map_data.get_entity_geo();

	for (int e = 0; e < entities.size(); e++) {
		entity_geo[e].brushes.reserve(entities[e].brushes.size());
		for (int i = 0; i < entity_geo[e].brushes.size(); i++)
			entity_geo[e].brushes.push_back(BrushGeometry());

		std::vector<Brush>& brushes = map_data.get_brushes(e);
		std::vector<BrushGeometry>& brush_geo = map_data.get_brush_geo(e);
		for (int b = 0; b < entities[e].brushes.size(); b++) {
			brush_geo[b].faces.reserve(brushes[b].faces.size());
			for (int i = 0; i < brush_geo[b].faces.size(); i++)
				brush_geo[b].faces.push_back(FaceGeometry());
		}
	}

	// TODO: Multithread?
	generate_and_find_centers(0, entities.size());
	wind_face_vertices(0, entities.size());
	index_face_vertices(0, entities.size());
}

void GeoGenerator::index_face_vertices(int start_entity_index, int end_entity_index) {
	for (int e = start_entity_index; e < end_entity_index; e++)	{
		std::vector<BrushGeometry>& brush_geo = map_data.get_brush_geo(e);
		for (int b = 0; b < brush_geo.size(); b++) {
			std::vector<FaceGeometry>& face_geo_vec = map_data.get_face_geo(e, b);
			for (int f = 0; f < face_geo_vec.size(); f++) {
				FaceGeometry& face_geo = face_geo_vec[f];
				if (face_geo.vertices.size() < 3)
					continue;

				face_geo.indices.reserve((face_geo.vertices.size() - 2) * 3);
				for (int i = 0; i < face_geo.vertices.size() - 2; i++) {
					face_geo.indices.push_back(0);
					face_geo.indices.push_back(i + 1);
					face_geo.indices.push_back(i + 2);
				}
			}
		}
	}
}

void GeoGenerator::wind_face_vertices(int start_entity_index, int end_entity_index) {
	std::vector<EntityGeometry>& entity_geo = map_data.get_entity_geo();
	for (int e = start_entity_index; e < end_entity_index; e++) {
		for (int b = 0; b < entity_geo[e].brushes.size(); b++) {
			std::vector<Face>& faces = map_data.get_faces(e, b);
			std::vector<FaceGeometry>& face_geo = map_data.get_face_geo(e, b);
			for (int f = 0; f < faces.size(); f++) {
				Face& face = faces[f];
				std::vector<FaceVertex>& vertices = face_geo[f].vertices;

				if (vertices.size() < 3)
					continue;

				Vector3 wind_face_basis = (vertices[1].vertex - vertices[0].vertex).normalized();
				Vector3 wind_face_center = Vector3();
				Vector3 wind_face_normal = face.plane_normal.normalized();

				for (int v = 0; v < vertices.size(); v++)
					wind_face_center += vertices[v].vertex;
				wind_face_center /= (float)vertices.size();

				std::sort(vertices.begin(), vertices.end(), [&wind_face_basis,& wind_face_normal,& wind_face_center](const FaceVertex& a, const FaceVertex& b) {
					Vector3 u = wind_face_basis;
					Vector3 v = u.cross(wind_face_normal);

					Vector3 loc_a = a.vertex - wind_face_center;
					float a_pu = loc_a.dot(u);
					float a_pv = loc_a.dot(v);

					Vector3 loc_b = b.vertex - wind_face_center;
					float b_pu = loc_b.dot(u);
					float b_pv = loc_b.dot(v);

					float a_angle = atan2(a_pv, a_pu);
					float b_angle = atan2(b_pv, b_pu);

					if (a_angle == b_angle)
						return 0;
					return a_angle > b_angle ? 1 : -1;
				});
			}
		}
	}
}

void GeoGenerator::generate_and_find_centers(int start_entity_index, int end_entity_index) {
	std::vector<Entity>& entities = map_data.get_entities();
	for (int e = start_entity_index; e < end_entity_index; e++) {
		Entity& entity = entities[e];
		entity.center = Vector3();

		std::vector<Brush>& brushes = map_data.get_brushes(e);
		std::vector<BrushGeometry>& brush_geo = map_data.get_brush_geo(e);
		for (int b = 0; b < brushes.size(); b++) {
			Brush& brush = brushes[b];
			brush.center = Vector3();
			int vertex_count = 0;

			generate_brush_vertices(e, b);

			std::vector<FaceGeometry>& face_geo = map_data.get_face_geo(e, b);
			for (int f = 0; f < face_geo.size(); f++) {
				std::vector<FaceVertex>& vertices = face_geo[f].vertices;
				for (int v = 0; v < vertices.size(); v++) {
					brush.center += vertices[v].vertex;
					vertex_count++;
				}
			}

			if (vertex_count > 0)
				brush.center /= (float)vertex_count;
			//entity.center += brush.center;
		}

		if (brushes.size() > 0)
			entity.center /= (float)brushes.size();
	}
}

void GeoGenerator::generate_brush_vertices(int entity_index, int brush_index) {
	std::vector<Entity>& entities = map_data.get_entities();
	Entity& entity = entities[entity_index];

	std::vector<Brush>& brushes = map_data.get_brushes(entity_index);
	Brush& brush = brushes[brush_index];
	int face_count = brush.faces.size();

	std::vector<Face>& faces = map_data.get_faces(entity_index, brush_index);
	std::vector<FaceGeometry>& face_geos = map_data.get_face_geo(entity_index, brush_index);
	std::vector<TextureData>& textures = map_data.get_textures();

	bool phong = (entity.properties.get("_phong", String("0")) == String("1"));
	String phong_angle_str = entity.properties.get("_phong_angle", "89.0");
	float phong_angle = phong_angle_str.is_valid_float() ? phong_angle_str.to_float() : 89.0f;

	for (int f0 = 0; f0 < face_count; f0++) {
		Face& face = faces[f0];
		FaceGeometry& face_geo = face_geos[f0];
		TextureData& texture = textures[face.texture_index];

		for (int f1 = 0; f1 < face_count; f1++) {
			for (int f2 = 0; f2 < face_count; f2++) {
				Vector3 vertex = Vector3();

				if (!intersect_faces(faces[f0], faces[f1], faces[f2], vertex))
					continue;

				if (!vertex_in_hull(brush.faces, vertex))
					continue;

				// If we already generated a vertex close enough to this one, then merge them.
				bool merged = false;
				for (int f3 = 0; f3 <= f0; f3++) {
					FaceGeometry& other_face_geo = face_geos[f3];
					for (int i = 0; i < other_face_geo.vertices.size(); i++) {
						if (other_face_geo.vertices[i].vertex.distance_to(vertex) < CMP_EPSILON) {
							vertex = other_face_geo.vertices[i].vertex;
							merged = true;
							break;
						}
					}
					if (merged)
						break;
				}

				Vector3 normal = Vector3();
				if (phong) {
					float threshold = cos((phong_angle + 0.01f) * 0.0174533f);
					normal = face.plane_normal;
					if (face.plane_normal.dot(faces[f1].plane_normal) > threshold)
						normal += faces[f1].plane_normal;
					if (face.plane_normal.dot(faces[f2].plane_normal) > threshold)
						normal += faces[f2].plane_normal;
				}
				else
					normal = face.plane_normal;

				Vector2 uv = Vector2();
				Vector4 tangent = Vector4();

				if (face.is_valve_uv) {
					uv = get_valve_uv(vertex, face, texture.width, texture.height);
					tangent = get_valve_tangent(face);
				}
				else {
					uv = get_standard_uv(vertex, face, texture.width, texture.height);
					tangent = get_standard_tangent(face);
				}

				// Check for a duplicate vertex in the current face.
				int duplicate_index = -1;
				for (int i = 0; i < face_geo.vertices.size(); i++) {
					if (face_geo.vertices[i].vertex == vertex) {
						duplicate_index = i;
						break;
					}
				}

				if (duplicate_index < 0) {
					FaceVertex new_vert = FaceVertex();
					new_vert.vertex = vertex;
					new_vert.normal = normal;
					new_vert.tangent = tangent;
					new_vert.uv = uv;
					face_geo.vertices.push_back(new_vert);
				}
				else if (phong) {
					FaceVertex duplicate = face_geo.vertices[duplicate_index];
					duplicate.normal += normal;
					face_geo.vertices[duplicate_index] = duplicate;
				}
			}
		}
	}

	for (int i = 0; i < face_geos.size(); i++) {
		std::vector<FaceVertex>& verts = face_geos[i].vertices;
		for (int j = 0; j < verts.size(); j++)
			verts[j].normal = verts[j].normal.normalized();
	}
}

bool GeoGenerator::intersect_faces(Face& f0, Face& f1, Face& f2, Vector3& vertex) {
	Vector3 n0 = f0.plane_normal;
	Vector3 n1 = f1.plane_normal;
	Vector3 n2 = f2.plane_normal;

	float denom = n0.cross(n1).dot(n2);
	if (denom < CMP_EPSILON)
		return false;

	vertex = (n1.cross(n2) * f0.plane_dist + n2.cross(n0) * f1.plane_dist + n0.cross(n1) * f2.plane_dist) / denom;

	return true;
}

bool GeoGenerator::vertex_in_hull(std::vector<Face>& faces, Vector3& vertex) {
	for (int i = 0; i < faces.size(); i++) {
		float proj = faces[i].plane_normal.dot(vertex);
		if (proj > faces[i].plane_dist && abs(faces[i].plane_dist - proj) > CMP_EPSILON)
			return false;
	}
	return true;
}

Vector2 GeoGenerator::get_standard_uv(Vector3 vertex, Face& face, int texW, int texH) {
	Vector2 uv_out = Vector2();

	float du = abs(face.plane_normal.dot(UP_VECTOR));
	float dr = abs(face.plane_normal.dot(RIGHT_VECTOR));
	float df = abs(face.plane_normal.dot(FORWARD_VECTOR));

	if (du >= dr && du >= df)
		uv_out = Vector2(vertex.x, -vertex.y);
	else if (dr >= du && dr >= df)
		uv_out = Vector2(vertex.x, -vertex.z);
	else if (df >= du && df >= dr)
		uv_out = Vector2(vertex.y, -vertex.z);

	float angle = Math::deg_to_rad(face.uv_extra.rot);
	uv_out = Vector2(
		uv_out.x * cos(angle) - uv_out.y * sin(angle),
		uv_out.x * sin(angle) + uv_out.y * cos(angle));

	uv_out.x /= texW;
	uv_out.y /= texH;

	uv_out.x /= face.uv_extra.scale_x;
	uv_out.y /= face.uv_extra.scale_y;

	uv_out.x += face.uv_standard.x / texW;
	uv_out.y += face.uv_standard.y / texH;

	return uv_out;
}

Vector2 GeoGenerator::get_valve_uv(Vector3 vertex, Face& face, int texW, int texH) {
	Vector2 uv_out = Vector2();
	Vector3 u_axis = face.uv_valve.u.axis;
	Vector3 v_axis = face.uv_valve.v.axis;
	float u_shift = face.uv_valve.u.offset;
	float v_shift = face.uv_valve.v.offset;

	uv_out.x = u_axis.dot(vertex);
	uv_out.y = v_axis.dot(vertex);

	uv_out.x /= texW;
	uv_out.y /= texH;

	uv_out.x /= face.uv_extra.scale_x;
	uv_out.y /= face.uv_extra.scale_y;

	uv_out.x += u_shift / texW;
	uv_out.y += v_shift / texH;

	return uv_out;
}

Vector4 GeoGenerator::get_standard_tangent(Face& face) {
	float du = face.plane_normal.dot(UP_VECTOR);
	float dr = face.plane_normal.dot(RIGHT_VECTOR);
	float df = face.plane_normal.dot(FORWARD_VECTOR);
	float dua = abs(du);
	float dra = abs(dr);
	float dfa = abs(df);

	Vector3 u_axis = Vector3();
	float v_sign = 0.0f;

	if (dua >= dra && dua >= dfa) {
		u_axis = FORWARD_VECTOR;
		v_sign = Math::sign(du);
	}
	else if (dra >= dua && dra >= dfa) {
		u_axis = FORWARD_VECTOR;
		v_sign = -Math::sign(dr);
	}
	else if (dfa >= dua && dfa >= dra) {
		u_axis = RIGHT_VECTOR;
		v_sign = Math::sign(df);
	}

	v_sign *= Math::sign(face.uv_extra.scale_y);
	u_axis = u_axis.rotated(face.plane_normal, Math::deg_to_rad(-face.uv_extra.rot) * v_sign);

	return Vector4(u_axis.x, u_axis.y, u_axis.z, v_sign);
}

Vector4 GeoGenerator::get_valve_tangent(Face& face) {
	Vector3 u_axis = face.uv_valve.u.axis.normalized();
	Vector3 v_axis = face.uv_valve.v.axis.normalized();
	float v_sign = -Math::sign(face.plane_normal.cross(u_axis).dot(v_axis));

	return Vector4(u_axis.x, u_axis.y, u_axis.z, v_sign);
}

int GeoGenerator::get_brush_vertex_count(int entity_index, int brush_index) {
	int count = 0;
	BrushGeometry& brush_geo = map_data.entity_geo[entity_index].brushes[brush_index];
	for (int i = 0; i < brush_geo.faces.size(); i++) {
		count += brush_geo.faces[i].vertices.size();
	}
	return count;
}

int GeoGenerator::get_brush_index_count(int entity_index, int brush_index) {
	int count = 0;
	BrushGeometry& brush_geo = map_data.entity_geo[entity_index].brushes[brush_index];
	for (int i = 0; i < brush_geo.faces.size(); i++)
		count += brush_geo.faces[i].indices.size();
	return count;
}