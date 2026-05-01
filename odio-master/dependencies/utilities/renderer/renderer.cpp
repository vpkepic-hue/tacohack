/* defines */
#define _CRT_SECURE_NO_WARNINGS

/* includes */
#include "renderer.hpp"

/* prefine */
render* draw_list;

/* init device */
void render::init_device() {
	/* setup shaders */
	device->SetVertexShader(nullptr);
	device->SetPixelShader(nullptr);
	device->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
	device->SetRenderState(D3DRS_LIGHTING, false);
	device->SetRenderState(D3DRS_FOGENABLE, false);
	device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
	device->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);

	/* setup states */
	device->SetRenderState(D3DRS_ZENABLE, D3DZB_FALSE);
	device->SetRenderState(D3DRS_SCISSORTESTENABLE, true);
	device->SetRenderState(D3DRS_ZWRITEENABLE, false);
	device->SetRenderState(D3DRS_STENCILENABLE, false);

	/* setup states for fonts */
	device->SetRenderState(D3DRS_MULTISAMPLEANTIALIAS, true);
	device->SetRenderState(D3DRS_ANTIALIASEDLINEENABLE, true);

	/* setup states for render system */
	device->SetRenderState(D3DRS_ALPHABLENDENABLE, true);
	device->SetRenderState(D3DRS_ALPHATESTENABLE, false);
	device->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, true);
	device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	device->SetRenderState(D3DRS_SRCBLENDALPHA, D3DBLEND_INVDESTALPHA);
	device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
	device->SetRenderState(D3DRS_DESTBLENDALPHA, D3DBLEND_ONE);

	/* setup states for color */
	device->SetRenderState(D3DRS_SRGBWRITEENABLE, false);
	device->SetRenderState(D3DRS_COLORWRITEENABLE, D3DCOLORWRITEENABLE_RED | D3DCOLORWRITEENABLE_GREEN | D3DCOLORWRITEENABLE_BLUE | D3DCOLORWRITEENABLE_ALPHA);

	/* setup states for textures */
	device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
	device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
	device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
	device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);

	/* init samples */
	device->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
	device->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
}

/* render->init_text setup */
int render::get_text_width(const char* text, LPD3DXFONT font) {
	RECT rcRect = { 0, 0, 0, 0 };
	if (font)
	{
		font->DrawText(NULL, text, strlen(text), &rcRect, DT_CALCRECT,
			D3DCOLOR_XRGB(0, 0, 0));
	}

	return rcRect.right - rcRect.left;
}

int render::get_text_height(const char* text, LPD3DXFONT font) {
	RECT rcRect = { 0, 0, 0, 0 };
	if (font)
	{
		font->DrawText(NULL, text, strlen(text), &rcRect, DT_CALCRECT,
			D3DCOLOR_XRGB(0, 0, 0));
	}

	return rcRect.bottom - rcRect.top;
}

void render::text(float x, float y, LPD3DXFONT font, std::string text, color c, bool center, int drop_shadow, color shadow_color) {
	if (center)
		x -= (get_text_width(text.c_str(), font) / 2);

	RECT DrawArea = { x, y, 1920, DrawArea.top + 200 };

	// draw drop shadows
	if (drop_shadow == 1)
	{
		// draws a shadow 1px down and 1px right of the text
		RECT DrawArea2 = { x + 1, y + 1, 1920, DrawArea.top + 200 };
		font->DrawTextA(NULL, text.c_str(), -1, &DrawArea2, 0, D3DCOLOR_RGBA(shadow_color.r, shadow_color.g, shadow_color.b, shadow_color.a));
	}
	else if (drop_shadow == 2)
	{
		// draws a shadow all around the text
		RECT DrawArea2 = { x + 1.f, y, 1920, DrawArea.top + 200 };
		RECT DrawArea3 = { x - 1.f, y, 1920, DrawArea.top + 200 };
		RECT DrawArea4 = { x, y + 1.f, 1920, DrawArea.top + 200 };
		RECT DrawArea5 = { x, y - 1.f, 1920, DrawArea.top + 200 };
		font->DrawTextA(NULL, text.c_str(), -1, &DrawArea2, 0, D3DCOLOR_RGBA(shadow_color.r, shadow_color.g, shadow_color.b, shadow_color.a));
		font->DrawTextA(NULL, text.c_str(), -1, &DrawArea3, 0, D3DCOLOR_RGBA(shadow_color.r, shadow_color.g, shadow_color.b, shadow_color.a));
		font->DrawTextA(NULL, text.c_str(), -1, &DrawArea4, 0, D3DCOLOR_RGBA(shadow_color.r, shadow_color.g, shadow_color.b, shadow_color.a));
		font->DrawTextA(NULL, text.c_str(), -1, &DrawArea5, 0, D3DCOLOR_RGBA(shadow_color.r, shadow_color.g, shadow_color.b, shadow_color.a));
	}

	// draw the text
	font->DrawTextA(NULL, text.c_str(), -1, &DrawArea, 0, D3DCOLOR_RGBA(c.r, c.g, c.b, c.a));
}

/* render->gradient setup */
void render::gradient_vertical(vec2_t a, vec2_t b, color c_a, color c_b) {
	b += a;

	vertice_t verts[4] = {
		{ a.x, a.y, 0.01f, 0.01f, D3DCOLOR_RGBA(c_a.r, c_a.g, c_a.b, c_a.a) },
	{ b.x, a.y, 0.01f, 0.01f, D3DCOLOR_RGBA(c_a.r, c_a.g, c_a.b, c_a.a) },
	{ a.x, b.y, 0.01f, 0.01f, D3DCOLOR_RGBA(c_b.r, c_b.g, c_b.b, c_b.a) },
	{ b.x, b.y, 0.01f, 0.01f, D3DCOLOR_RGBA(c_b.r, c_b.g, c_b.b, c_b.a) }
	};

	device->SetTexture(0, nullptr);
	device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, &verts, 20);
}

void render::gradient_vertical_init(float x, float y, float w, float h, color c_a, color c_b) {
	gradient_vertical({ x, y }, { w, h }, c_a, c_b);
}

void render::gradient_horizontal(vec2_t a, vec2_t b, color c_a, color c_b) {
	b += a;

	vertice_t verts[4] = {
		{ a.x, a.y, 0.01f, 0.01f, D3DCOLOR_RGBA(c_a.r, c_a.g, c_a.b, c_a.a) },
	{ a.x, b.y, 0.01f, 0.01f, D3DCOLOR_RGBA(c_a.r, c_a.g, c_a.b, c_a.a) },
	{ b.x, a.y, 0.01f, 0.01f, D3DCOLOR_RGBA(c_b.r, c_b.g, c_b.b, c_b.a) },
	{ b.x, b.y, 0.01f, 0.01f, D3DCOLOR_RGBA(c_b.r, c_b.g, c_b.b, c_b.a) }
	};

	device->SetTexture(0, nullptr);
	device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, &verts, 20);
}

void render::gradient_horizontal_init(float x, float y, float w, float h, color c_a, color c_b) {
	gradient_horizontal({ x, y }, { w, h }, c_a, c_b);
}

/* render->line setup */
void render::line(vec2_t a, vec2_t b, color c) {
	vertice_t verts[2] = {
		{ a.x, a.y, 0.01f, 0.01f, D3DCOLOR_RGBA(c.r, c.g, c.b, c.a) },
	{ b.x, b.y, 0.01f, 0.01f, D3DCOLOR_RGBA(c.r, c.g, c.b, c.a) }
	};

	device->SetTexture(0, nullptr);
	device->DrawPrimitiveUP(D3DPT_LINELIST, 1, &verts, 20);
}

void render::line_init(float x, float y, float x1, float x2, color c) {
	line({ x, y }, { x1, x2 }, c);
}

/* render->rect setup */
void render::rect(vec2_t a, vec2_t b, color c) {
	b += a;

	b.x -= 1;
	b.y -= 1;

	vertice_t verts[5] = {
		{ float(a.x), float(a.y), 0.01f, 0.01f, D3DCOLOR_RGBA(c.r, c.g, c.b, c.a) },
		{ float(b.x), float(a.y), 0.01f, 0.01f, D3DCOLOR_RGBA(c.r, c.g, c.b, c.a) },
		{ float(b.x), float(b.y), 0.01f, 0.01f, D3DCOLOR_RGBA(c.r, c.g, c.b, c.a) },
		{ float(a.x), float(b.y), 0.01f, 0.01f, D3DCOLOR_RGBA(c.r, c.g, c.b, c.a) },
		{ float(a.x), float(a.y), 0.01f, 0.01f, D3DCOLOR_RGBA(c.r, c.g, c.b, c.a) }
	};

	device->SetTexture(0, nullptr);
	device->DrawPrimitiveUP(D3DPT_LINESTRIP, 4, &verts, 20);
}

void render::rect_init(float x, float y, float w, float h, color c) {
	rect({ x, y }, { w + 1, h + 1 }, c);
}

/* render->filled_rect setup */
void render::rect_fill(vec2_t a, vec2_t b, color c) {
	b += a;

	vertice_t verts[4] = {
		{ a.x, a.y, 0.01f, 0.01f, D3DCOLOR_RGBA(c.r, c.g, c.b, c.a) },
	{ b.x, a.y, 0.01f, 0.01f, D3DCOLOR_RGBA(c.r, c.g, c.b, c.a) },
	{ a.x, b.y, 0.01f, 0.01f, D3DCOLOR_RGBA(c.r, c.g, c.b, c.a) },
	{ b.x, b.y, 0.01f, 0.01f, D3DCOLOR_RGBA(c.r, c.g, c.b, c.a) }
	};

	device->SetTexture(0, nullptr);
	device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, &verts, 20);
}

void render::rect_fill_init(float x, float y, float w, float h, color c) {
	rect_fill({ x, y }, { w, h }, c);
}

unsigned long srender::fonts::watermark_font;

#include "../../../core/config/config.h"
void srender::initialize() {
	srender::fonts::watermark_font = interfaces::surface->font_create();
	bool font_flags = config::get().font_flags;
	switch (config::get().font_flags) {

	case 0:
		interfaces::surface->set_font_glyph(srender::fonts::watermark_font, config::get().esp_font.c_str(), config::get().esp_font_size, 100, 0, 0, font_flags::fontflag_dropshadow);

		break;

	case 1:

		interfaces::surface->set_font_glyph(srender::fonts::watermark_font, config::get().esp_font.c_str(), config::get().esp_font_size, 100, 0, 0, font_flags::fontflag_outline);

		break;

	case 2:

		interfaces::surface->set_font_glyph(srender::fonts::watermark_font, config::get().esp_font.c_str(), config::get().esp_font_size, 100, 0, 0, font_flags::fontflag_none);

		break;

	case 3:

		interfaces::surface->set_font_glyph(srender::fonts::watermark_font, config::get().esp_font.c_str(), config::get().esp_font_size, 100, 0, 0, font_flags::fontflag_dropshadow | fontflag_antialias);

		break;

		console::log("[setup] render initialized!\n");
	}
}

void srender::line(std::int32_t x1, std::int32_t y1, std::int32_t x2, std::int32_t y2, color colour) {
	interfaces::surface->set_drawing_color(colour.r, colour.g, colour.b, colour.a);
	interfaces::surface->draw_line(x1, y1, x2, y2);
}

void srender::text(std::int32_t x, std::int32_t y, unsigned long font, const wchar_t* text, bool centered, color color) {
	interfaces::surface->draw_text_font(font);
	int text_width, text_height;

	if (centered) {
		interfaces::surface->get_text_size(font, text, text_width, text_height);
		interfaces::surface->draw_text_pos(x - text_width / 2, y);
	}
	else
		interfaces::surface->draw_text_pos(x, y);

	interfaces::surface->set_text_color(color.r, color.g, color.b, color.a);
	interfaces::surface->draw_render_text(text, wcslen(text));
}

void srender::text(std::int32_t x, std::int32_t y, unsigned long font, std::string text, bool centered, color color) {
	wchar_t temp[128];
	int text_width, text_height;
	if (MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, temp, 128) > 0) {
		interfaces::surface->draw_text_font(font);
		if (centered) {
			interfaces::surface->get_text_size(font, temp, text_width, text_height);
			interfaces::surface->draw_text_pos(x - text_width / 2, y);
		}
		else
			interfaces::surface->draw_text_pos(x, y);
		interfaces::surface->set_text_color(color.r, color.g, color.b, color.a);
		interfaces::surface->draw_render_text(temp, wcslen(temp));
	}
}

void srender::rect(std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height, color color) {
	interfaces::surface->set_drawing_color(color.r, color.g, color.b, color.a);
	interfaces::surface->draw_outlined_rect(x, y, width, height);
}

void srender::filled_rect(std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height, color color) {
	interfaces::surface->set_drawing_color(color.r, color.g, color.b, color.a);
	interfaces::surface->draw_filled_rectangle(x, y, width, height);
}

void srender::outline(std::int32_t x, std::int32_t y, std::int32_t width, std::int32_t height, color color) {
	interfaces::surface->set_drawing_color(color.r, color.g, color.b, color.a);
	interfaces::surface->draw_outlined_rect(x, y, width, height);
}

void srender::textured_polygon(std::int32_t vertices_count, vertex_t* vertices, color color) {
	static unsigned char buf[4] = { 255, 255, 255, 255 };
	unsigned int texture_id{};
	if (!texture_id) {
		texture_id = interfaces::surface->create_new_texture_id(true);
		interfaces::surface->set_texture_rgba(texture_id, buf, 1, 1);
	}
	interfaces::surface->set_drawing_color(color.r, color.g, color.b, color.a);
	interfaces::surface->set_texture(texture_id);
	interfaces::surface->draw_polygon(vertices_count, vertices);
}

void srender::circle(std::int32_t x, std::int32_t y, std::int32_t radius, std::int32_t segments, color color) {
	float step = M_PI * 2.0 / segments;
	for (float a = 0; a < (M_PI * 2.0); a += step) {
		float x1 = radius * cos(a) + x;
		float y1 = radius * sin(a) + y;
		float x2 = radius * cos(a + step) + x;
		float y2 = radius * sin(a + step) + y;
		interfaces::surface->set_drawing_color(color.r, color.g, color.b, color.a);
		interfaces::surface->draw_line(x1, y1, x2, y2);
	}
}

vec2_t srender::get_text_size(unsigned long font, std::string text) {
	std::wstring a(text.begin(), text.end());
	const wchar_t* wstr = a.c_str();
	static int w, h;

	interfaces::surface->get_text_size(font, wstr, w, h);
	return { static_cast<float>(w), static_cast<float>(h) };
}

void srender::add_textured_polygon(int n, vertex_t* vertice, int r, int g, int b, int a) {
	static int texture_id = interfaces::surface->create_new_texture_id(true);
	static unsigned char buf[4] = { 255, 255, 255, 255 };
	interfaces::surface->set_drawing_color(r, g, b, a);
	interfaces::surface->set_texture(texture_id);
	interfaces::surface->draw_textured_polygon(n, vertice);
}

void srender::draw_filled_triangle(std::array< vec2_t, 3 >points, color colour) {
	std::array< vertex_t, 3 >vertices{ vertex_t(points.at(0)), vertex_t(points.at(1)), vertex_t(points.at(2)) };
	add_textured_polygon(3, vertices.data(), colour.r, colour.g, colour.b, colour.a);
}
