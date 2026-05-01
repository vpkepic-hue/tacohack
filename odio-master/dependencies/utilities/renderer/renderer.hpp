#pragma once
#include "../../utilities/csgo.hpp"
#include <d3dx9core.h>
#include <vector>
#include <array>
#include <mutex>
#include <shared_mutex>

/* source sdk includes */
#include "../../../source-sdk/misc/color.hpp"
#include "../../../source-sdk/math/vector2d.hpp"
#include "../../../dependencies/utilities/singleton.hpp"
#include "../../../source-sdk/structs/vertex_t.hpp"
#include "../../interfaces/interfaces.hpp"

/* struct helpers */
struct vertice_t
{
	float x, y, z, rhw;
	int c;
};

/* class: render */
class render {
public:
	render(IDirect3DDevice9* device)
	{
		this->device = device;
		this->vertex_shader = vertex_shader;

		device->GetViewport(&screen_size);
	}

	IDirect3DVertexShader9* vertex_shader;
	IDirect3DDevice9* device;
	D3DVIEWPORT9 screen_size;

	void init_device();

	int get_text_width(const char* text, LPD3DXFONT font);
	int get_text_height(const char* text, LPD3DXFONT font);
	void text(float x, float y, LPD3DXFONT font, std::string text, color c, bool centered = false, int drop_shadow = 1, color shadow_color = color(0, 0, 0, 255));

	void line(vec2_t a, vec2_t b, color c);
	void line_init(float x, float y, float x1, float x2, color c);

	void rect_fill(vec2_t a, vec2_t b, color c);
	void rect_fill_init(float x, float y, float w, float h, color c);

	void rect(vec2_t a, vec2_t b, color c);
	void rect_init(float x, float y, float w, float h, color c);

	void gradient_vertical(vec2_t a, vec2_t b, color c_a, color c_b);
	void gradient_vertical_init(float x, float y, float w, float h, color c_a, color c_b);
	void gradient_horizontal(vec2_t a, vec2_t b, color c_a, color c_b);
	void gradient_horizontal_init(float x, float y, float w, float h, color c_a, color c_b);

	void set_viewport(D3DVIEWPORT9 vp)
	{
		device->SetViewport(&vp);
	}

	D3DVIEWPORT9 get_viewport()
	{
		D3DVIEWPORT9 vp;
		device->GetViewport(&vp);
		return vp;
	}

	struct
	{
		LPD3DXFONT main_font;
		LPD3DXFONT tahoma;
		LPD3DXFONT calibri;
		LPD3DXFONT indicator_font;
	} fonts;
};
extern render* draw_list;

enum font_flags {
	fontflag_none,
	fontflag_italic = 0x001,
	fontflag_underline = 0x002,
	fontflag_strikeout = 0x004,
	fontflag_symbol = 0x008,
	fontflag_antialias = 0x010,
	fontflag_gaussianblur = 0x020,
	fontflag_rotary = 0x040,
	fontflag_dropshadow = 0x080,
	fontflag_additive = 0x100,
	fontflag_outline = 0x200,
	fontflag_custom = 0x400,
	fontflag_bitmap = 0x800,
};

namespace srender {

	void initialize();

	void line(std::int32_t from_x, std::int32_t from_y, std::int32_t to_x, std::int32_t to_y, color color);
	void text(std::int32_t x, std::int32_t y, unsigned long font, const wchar_t* text, bool centered, color color);
	void text(std::int32_t x, std::int32_t y, unsigned long font, std::string text, bool centered, color color);
	void rect(std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height, color color);
	void filled_rect(std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height, color color);
	void outline(std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height, color color);
	void textured_polygon(std::int32_t vertices_count, vertex_t* vertices, color color);
	void circle(std::int32_t x, std::int32_t y, std::int32_t radius, std::int32_t segments, color color);
	vec2_t get_text_size(unsigned long font, std::string text);
	void add_textured_polygon(int n, vertex_t* vertice, int r, int g, int b, int a);
	void draw_filled_triangle(std::array< vec2_t, 3 >points, color colour);

	namespace fonts {
		extern unsigned long watermark_font;
	}
}
