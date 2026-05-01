#pragma once
#include <cstdint>

// Forward declarations
template<typename T>
struct utl_vector_t {
    T* memory;
    int allocation_count;
    int grow_size;
    int size;
    T* elements;
};

// Panorama UI Panel class
class c_ui_panel {
public:
    virtual ~c_ui_panel() = 0;
    
    // Virtual functions (offsets may vary)
    char pad_0x0008[0x8]; // 0x0008
    
    const char* get_panel_id() {
        using fn = const char*(__thiscall*)(void*);
        return utilities::call_virtual<fn>(this, 9)(this);
    }
    
    c_ui_panel* get_parent() {
        using fn = c_ui_panel*(__thiscall*)(void*);
        return utilities::call_virtual<fn>(this, 25)(this);
    }
    
    void set_visible(bool visible) {
        using fn = void(__thiscall*)(void*, bool);
        return utilities::call_virtual<fn>(this, 27)(this, visible);
    }
    
    c_ui_panel* find_child_traverse(const char* id) {
        using fn = c_ui_panel*(__thiscall*)(void*, const char*);
        return utilities::call_virtual<fn>(this, 41)(this, id);
    }
    
    void find_children_with_class_traverse(const char* class_name, utl_vector_t<c_ui_panel*>* out) {
        using fn = void(__thiscall*)(void*, const char*, utl_vector_t<c_ui_panel*>*);
        return utilities::call_virtual<fn>(this, 42)(this, class_name, out);
    }
};

// Panorama UI Engine class
class c_ui_engine {
public:
    virtual ~c_ui_engine() = 0;
    
    bool is_valid_panel_pointer(c_ui_panel* panel) {
        using fn = bool(__thiscall*)(void*, c_ui_panel*);
        return utilities::call_virtual<fn>(this, 36)(this, panel);
    }
    
    c_ui_panel* get_last_dispatched_event_target_panel() {
        using fn = c_ui_panel*(__thiscall*)(void*);
        return utilities::call_virtual<fn>(this, 56)(this);
    }
    
    void run_script(c_ui_panel* panel, const char* script, const char* schema_path) {
        using fn = void(__thiscall*)(void*, c_ui_panel*, const char*, const char*, int, int, bool);
        return utilities::call_virtual<fn>(this, 113)(this, panel, script, schema_path, 8, 10, false);
    }
};

// Panorama interface
class i_panorama_ui_engine {
public:
    virtual ~i_panorama_ui_engine() = 0;
    
    c_ui_engine* access_ui_engine() {
        using fn = c_ui_engine*(__thiscall*)(void*);
        return utilities::call_virtual<fn>(this, 11)(this);
    }
};
