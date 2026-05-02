#include "RegisterTypes.h"

#include "core/Qodot.h"

#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/godot.hpp>

using namespace godot;

void initialize_qodot_module(ModuleInitializationLevel p_level) {
    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
        return;
    }

    // Resources
    ClassDB::register_class<QuakeMapFile>();
    ClassDB::register_class<QuakePaletteFile>();
    ClassDB::register_class<QuakeWadFile>();
    ClassDB::register_class<QuakeWadImportPlugin>();
    ClassDB::register_class<QodotWorldspawnLayer>();
    
    // Game Definitions
    ClassDB::register_class<QodotFGDClass>();
    ClassDB::register_class<QodotFGDBaseClass>();
    ClassDB::register_class<QodotFGDPointClass>();
    ClassDB::register_class<QodotFGDSolidClass>();
    ClassDB::register_class<QodotFGDFile>();
    ClassDB::register_class<TrenchBroomFaceAttrib>();
    ClassDB::register_class<TrenchBroomFaceAttribDefaults>();
    ClassDB::register_class<TrenchBroomTag>();

    // Node
}

void uninitialize_qodot_module(ModuleInitializationLevel p_level) {
    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
        return;
    }
}

extern "C" {
    // Initialization.
    GDExtensionBool GDE_EXPORT example_library_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, const GDExtensionClassLibraryPtr p_library, GDExtensionInitialization* r_initialization) {
        godot::GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

        init_obj.register_initializer(initialize_qodot_module);
        init_obj.register_terminator(uninitialize_qodot_module);
        init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

        return init_obj.init();
    }
}