#include "Qodot.h"
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/classes/file_access.hpp>

using namespace qodot;

MapParser::MapParser(MapData _map_data) {
	map_data = _map_data;
}

MapParser::~MapParser() {}

bool MapParser::load(String filename) {
	current_entity = Entity();
	current_brush = Brush();
	current_face = Face();

	component_index = 0;
	valve_uvs = false;

	scope = ParseScope::FILE;

	Ref<FileAccess> file = nullptr;
	file = file->open(filename, FileAccess::ModeFlags::READ);
	if (file.is_null()) {
		UtilityFunctions::printerr("Error: Failed to open map file (" + filename + ")");
		return false;
	}

	while (!file->eof_reached()) {
		String line = file->get_line();
		if (line.begins_with("//"))
			continue; // is a comment.

		List<String> tokens = custom_split(line);
		for (int i = 0; i < tokens.size(); i++) {
			parse_token(tokens[i]);
		}
	}

	UtilityFunctions::print("Map parsed: entities " + String::num((int)map_data.entities.size()));

	return true;
}

List<String> MapParser::custom_split(String s) {
	List<String> parts = List<String>();
	int start = 0;
	int i = 0;

	bool inside_string = false;

	while (i < s.length()) {
		if (s[i] == '"')
			inside_string = !inside_string;

		if ((s[i] == '\t' || s[i] == ' ') && !inside_string) {
			parts.push_back(s.substr(start, i - start));
			start = i + 1;
		}

		i++;
	}

	parts.push_back(s.substr(start, i - start));

	return parts;
}

void MapParser::parse_token(String token) {
	switch (scope) {
	case ParseScope::FILE:
		if (token == "{") {
			scope = ParseScope::ENTITY;
		}
		break;
	case ParseScope::ENTITY:
		if (token.begins_with("\"")) {
			prop_key = token.substr(1);
			if (prop_key.ends_with("\"")) {
				prop_key = prop_key.rstrip("\"");
				scope = ParseScope::PROPERTY_VALUE;
			}
		}
		else if (token == "{")
			scope = ParseScope::BRUSH;
		else if (token == "}") {
			commit_entity();
			scope = ParseScope::FILE;
		}

		break;
	case ParseScope::PROPERTY_VALUE:
		bool is_first = token.begins_with("\"");
		bool is_last = token.ends_with("\"");

		if (is_first && current_property != "")
			current_property = "";

		if (is_first || is_last)
			current_property += token;
		else
			current_property += (" " + token + " ");

		if (is_last) {
			String prop = current_property.substr(1, current_property.length() - 2);
			current_entity.properties[prop_key] = prop;
			scope = ParseScope::ENTITY;
		}

		break;
	case ParseScope::BRUSH:
		if (token == "(") {
			component_index = 0;
			scope = ParseScope::PLANE_0;
		}
		else if (token == "}") {
			commit_brush();
			scope = ParseScope::ENTITY;
		}
		break;
	case ParseScope::PLANE_0:
		if (token == ")") {
			component_index = 0;
			scope = ParseScope::PLANE_1;
		}
		else {
			switch (component_index) {
			case 0:
				current_face.plane_points.v0.x = token.to_float();;
				break;
			case 1:
				current_face.plane_points.v0.y = token.to_float();
				break;
			case 2:
				current_face.plane_points.v0.z = token.to_float();
				break;
			}
			component_index++;
		}
		break;
	case ParseScope::PLANE_1:
		if (token != "(") {
			if (token == ")") {
				component_index = 0;
				scope = ParseScope::PLANE_2;
			}
			else {
				switch (component_index) {
				case 0:
					current_face.plane_points.v1.x = token.to_float();
					break;
				case 1:
					current_face.plane_points.v1.y = token.to_float();
					break;
				case 2:
					current_face.plane_points.v1.z = token.to_float();
					break;
				}
				component_index++;
			}
		}
		break;
	case ParseScope::PLANE_2:
		if (token != "("){
			if (token == ")"){
				component_index = 0;
				scope = ParseScope::TEXTURE;
			}
			else{
				switch (component_index){
				case 0:
					current_face.plane_points.v2.x = token.to_float();
					break;
				case 1:
					current_face.plane_points.v2.y = token.to_float();
					break;
				case 2:
					current_face.plane_points.v2.z = token.to_float();
					break;
				}
				component_index++;
			}
		}
		break;
	case ParseScope::TEXTURE:
		current_face.texture_index = map_data.register_texture(token);
		scope = ParseScope::U;
		break;
	case ParseScope::U:
		if (token == "[") {
			valve_uvs = true;
			component_index = 0;
			scope = ParseScope::VALVE_U;
		}
		else {
			valve_uvs = false;
			current_face.uv_standard.x = token.to_float();
			scope = ParseScope::V;
		}
		break;
	case ParseScope::V:
		current_face.uv_standard.y = token.to_float();
		scope = ParseScope::ROT;
		break;
	case ParseScope::VALVE_U:
		if (token == "]") {
			component_index = 0;
			scope = ParseScope::VALVE_V;
		}
		else {
			switch (component_index) {
			case 0:
				current_face.uv_valve.u.axis.x = token.to_float();
				break;
			case 1:
				current_face.uv_valve.u.axis.y = token.to_float();
				break;
			case 2:
				current_face.uv_valve.u.axis.z = token.to_float();
				break;
			case 3:
				current_face.uv_valve.u.offset = token.to_float();
				break;
			}
			component_index++;
		}
		break;
	case ParseScope::VALVE_V:
		if (token != "[") {
			if (token == "]") {
				scope = ParseScope::ROT;
			}
			else {
				switch (component_index) {
				case 0:
					current_face.uv_valve.v.axis.x = token.to_float();
					break;
				case 1:
					current_face.uv_valve.v.axis.y = token.to_float();
					break;
				case 2:
					current_face.uv_valve.v.axis.z = token.to_float();
					break;
				case 3:
					current_face.uv_valve.v.offset = token.to_float();
					break;
				}
				component_index++;
			}
		}

		break;
	case ParseScope::ROT:
		current_face.uv_extra.rot = token.to_float();
		scope = ParseScope::U_SCALE;
		break;
	case ParseScope::U_SCALE:
		current_face.uv_extra.scale_x = token.to_float();
		scope = ParseScope::V_SCALE;
		break;
	case ParseScope::V_SCALE:
		current_face.uv_extra.scale_y = token.to_float();
		commit_face();
		scope = ParseScope::BRUSH;
		break;
	}
}

void MapParser::commit_entity() {
	current_entity.spawn_type = EntitySpawnType::ENTITY;
	map_data.entities.push_back(current_entity);
	current_entity = Entity();
}

void MapParser::commit_brush() {
	current_entity.brushes.push_back(current_brush);
	current_brush = Brush();
}

void MapParser::commit_face() {
	Vector3 v0v1 = current_face.plane_points.v1 - current_face.plane_points.v0;
	Vector3 v1v2 = current_face.plane_points.v2 - current_face.plane_points.v1;
	current_face.plane_normal = v1v2.cross(v0v1).normalized();
	current_face.plane_dist = current_face.plane_normal.dot(current_face.plane_points.v0);
	current_face.is_valve_uv = valve_uvs;

	current_brush.faces.push_back(current_face);
	current_face = Face();
}