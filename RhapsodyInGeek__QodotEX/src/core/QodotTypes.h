#ifndef QODOT_TYPES_H
#define QODOT_TYPES_H

namespace qodot
{
	enum EntitySpawnType {
		WORLDSPAWN = 0,
		MERGE_WORLDSPAWN = 1,
		ENTITY = 2,
		GROUP = 3
	};

	typedef struct FacePoints {
		Vector3 v0, v1, v2;
	} FacePoints;

	typedef struct ValveTextureAxis {
		Vector3 axis;
		float offset;
	} ValveTextureAxis;

	typedef struct ValveUV {
		ValveTextureAxis u, v;
	} ValveUV;

	typedef struct FaceUVExtra {
		float rot, scale_x, scale_y;
	} FaceUVExtra;

	typedef struct Face {
		FacePoints plane_points;
		Vector3 plane_normal;
		float plane_dist;
		int texture_index;
		bool is_valve_uv;
		Vector2 uv_standard;
		ValveUV uv_valve;
		FaceUVExtra uv_extra;
	} Face;

	typedef struct Brush {
		std::vector<Face> faces = {};
		Vector3 center;

		Brush() {
			center = Vector3();
		}
	} Brush;

	typedef struct Entity {
		Dictionary properties;
		std::vector<Brush> brushes;
		Vector3 center;
		EntitySpawnType spawn_type;

		Entity() {
			properties = Dictionary();
			brushes = {};
			center = Vector3();
			spawn_type = EntitySpawnType::ENTITY;
		}
	} Entity;

	typedef struct FaceVertex {
		Vector3 vertex;
		Vector3 normal;
		Vector2 uv;
		Vector4 tangent;
	} FaceVertex;

	class FaceGeometry
	{
	public:
		std::vector<FaceVertex> vertices = {};
		std::vector<int> indices = {};
	};

	class BrushGeometry
	{
	public:
		std::vector<FaceGeometry> faces = {};
	};

	class EntityGeometry
	{
	public:
		std::vector<BrushGeometry> brushes = {};
	};

	typedef struct TextureData {
		String name;
		int width, height;

		TextureData(String _name, int _width = 0, int _height = 0) {
			name = _name;
			width = _width;
			height = _height;
		}
	} TextureData;

	typedef struct WorldspawnLayer
	{
		int texture_index;
		bool build_visuals;

		WorldspawnLayer(int _texture_index, bool _build_visuals) {
			texture_index = _texture_index;
			build_visuals = _build_visuals;
		}
	} WorldspawnLayer;
}

#endif // !QODOT_TYPES_H