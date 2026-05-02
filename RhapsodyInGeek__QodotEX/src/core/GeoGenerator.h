#ifndef QODOT_GEO_GENERATOR_H
#define QODOT_GEO_GENERATOR_H

namespace qodot
{
	class GeoGenerator
	{
	private:
		// Min distance between two verts in a brush before they're merged. Higher values fix angled brushes near extents.
		float QODOT_EPSILON = 0.008f;
		Vector3 UP_VECTOR = Vector3(0.0f, 0.0f, 1.0f);
		Vector3 RIGHT_VECTOR = Vector3(0.0f, 1.0f, 0.0f);
		Vector3 FORWARD_VECTOR = Vector3(1.0f, 0.0f, 0.0f);

		void index_face_vertices(int start_entity_index, int end_entity_index);
		void wind_face_vertices(int start_entity_index, int end_entity_index);

		void generate_and_find_centers(int start_entity_index, int end_entity_index); // Theoretically thread safe.
		void generate_brush_vertices(int entity_index, int brush_index);
		bool intersect_faces(Face& f0, Face& f1, Face& f2, Vector3& vertex);
		bool vertex_in_hull(std::vector<Face>& faces, Vector3& vertex);

		Vector2 get_standard_uv(Vector3 vertex, Face& face, int tex_w, int tex_h);
		Vector2 get_valve_uv(Vector3 vertex, Face& face, int tex_w, int tex_h);
		Vector4 get_standard_tangent(Face& face);
		Vector4 get_valve_tangent(Face& face);

		int get_brush_vertex_count(int entity_index, int brush_index);
		int get_brush_index_count(int entity_index, int brush_index);
	public:
		MapData map_data;
		
		GeoGenerator(MapData _map_data = MapData());
		~GeoGenerator();
		void run();
	};
}

#endif // !QODOT_GEO_GENERATOR_H