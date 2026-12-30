#include "raylib.h"
#include <string>
#include <fstream>
#include <cstdio>
#include "nlohmann/json.hpp"

using json = nlohmann::json;

static json gCfg;

bool LoadConfig(const char* path) {
	std::ifstream f(path);
	if (!f.is_open()) return false;
	try { f >> gCfg; }
	catch (...) { return false; }
	return true;
}

void SaveConfig(const char* path) {
	std::ofstream f(path);
	f << gCfg.dump(4);
}


int main(void) {
	InitWindow(800, 450, "StupidDick");
	InitAudioDevice();

	std::string dir = GetApplicationDirectory();
	std::string sfxPath = dir + "res/Audio/impact_raw.wav";

	Sound impact = LoadSound(sfxPath.c_str());
	TraceLog(LOG_INFO, "sound loaded: %d, frames: %u", (int)(impact.frameCount > 0), impact.frameCount);

	while (!WindowShouldClose()) {
		if (IsKeyPressed(KEY_SPACE)) PlaySound(impact);

		BeginDrawing();
		ClearBackground(RAYWHITE);
		const char* line1 = "CALL ME MASTER";
		const char* line2 = "SPACE = impact";
		int fontSize = 24;
		int w1 = MeasureText(line1, fontSize);
		int w2 = MeasureText(line2, fontSize);
		int cx = GetScreenWidth() / 2;

		DrawText(line1, cx - w1 / 2, 190, fontSize, DARKGRAY);
		DrawText(line2, cx - w2 / 2, 220, fontSize, DARKGRAY);
		EndDrawing();
	}

	UnloadSound(impact);
	CloseAudioDevice();
	CloseWindow();
	return 0;
}