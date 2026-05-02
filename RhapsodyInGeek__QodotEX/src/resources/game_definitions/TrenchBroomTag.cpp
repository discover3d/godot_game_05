#include "../../core/Qodot.h"

TrenchBroomTag::TrenchBroomTag() {}
TrenchBroomTag::~TrenchBroomTag() {}

void TrenchBroomTag::set_tag_name(String _tag_name) { tag_name = _tag_name; }
String TrenchBroomTag::get_tag_name() { return tag_name; }
void TrenchBroomTag::set_tag_attributes(TypedArray<String> _tag_attributes) { tag_attributes = _tag_attributes; }
TypedArray<String> TrenchBroomTag::get_tag_attributes() { return tag_attributes; }
void TrenchBroomTag::set_tag_match_type(TagMatchType _tag_match_type) { tag_match_type = _tag_match_type; }
TrenchBroomTag::TagMatchType TrenchBroomTag::get_tag_match_type() { return tag_match_type; }
void TrenchBroomTag::set_tag_pattern(String _tag_pattern) { tag_pattern = _tag_pattern; }
String TrenchBroomTag::get_tag_pattern() { return tag_pattern; }
void TrenchBroomTag::set_texture_name(String _texture_name) { texture_name = _texture_name; }
String TrenchBroomTag::get_texture_name() { return texture_name; }

void TrenchBroomTag::_bind_methods() {
	BIND_ENUM_CONSTANT(TagMatchType::TEXTURE);
	BIND_ENUM_CONSTANT(TagMatchType::CONTENT_FLAG);
	BIND_ENUM_CONSTANT(TagMatchType::SURFACE_FLAG);
	BIND_ENUM_CONSTANT(TagMatchType::SURFACE_PARAM);
	BIND_ENUM_CONSTANT(TagMatchType::CLASSNAME);

	ClassDB::bind_method(D_METHOD("set_tag_name", "tag_name"), &TrenchBroomTag::set_tag_name);
	ClassDB::bind_method(D_METHOD("get_tag_name"), &TrenchBroomTag::get_tag_name);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "tag_name"), "set_tag_name", "get_tag_name");

	ClassDB::bind_method(D_METHOD("set_tag_attributes", "tag_attributes"), &TrenchBroomTag::set_tag_attributes);
	ClassDB::bind_method(D_METHOD("get_tag_attributes"), &TrenchBroomTag::get_tag_attributes);
	ADD_PROPERTY(PropertyInfo(Variant::ARRAY, "tag_attributes", PROPERTY_HINT_ARRAY_TYPE, "String"), "set_tag_attributes", "get_tag_attributes");

	ClassDB::bind_method(D_METHOD("set_tag_match_type", "tag_match_type"), &TrenchBroomTag::set_tag_match_type);
	ClassDB::bind_method(D_METHOD("get_tag_match_type"), &TrenchBroomTag::get_tag_match_type);
	ADD_PROPERTY(PropertyInfo(Variant::INT, "tag_match_type", PROPERTY_HINT_ENUM, "Texture,Content Flag,Surface Flag,Surface Param,Classname"), "set_tag_match_type", "get_tag_match_type");

	ClassDB::bind_method(D_METHOD("set_tag_pattern", "tag_pattern"), &TrenchBroomTag::set_tag_pattern);
	ClassDB::bind_method(D_METHOD("get_tag_pattern"), &TrenchBroomTag::get_tag_pattern);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "tag_pattern"), "set_tag_pattern", "get_tag_pattern");

	ClassDB::bind_method(D_METHOD("set_texture_name", "texture_name"), &TrenchBroomTag::set_texture_name);
	ClassDB::bind_method(D_METHOD("get_texture_name"), &TrenchBroomTag::get_texture_name);
	ADD_PROPERTY(PropertyInfo(Variant::STRING, "texture_name"), "set_texture_name", "get_texture_name");
}