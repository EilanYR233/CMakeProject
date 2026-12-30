#include "raylib.h"
#include <string>
#include <fstream>
#include <cstdio>
#include <filesystem>
#include "nlohmann/json.hpp"

using json = nlohmann::json;

static json gCfg = json::object();

bool LoadConfig(const char* path) {
	std::ifstream f(path);
	if (!f.is_open()) return false;
	try {
		f >> gCfg;
		if (!gCfg.is_object()) gCfg = json::object();
	}
	catch (...) { return false; }
	return true;
}

void SaveConfig(const char* path) {
	std::ofstream f(path);
	f << gCfg.dump(4);
}

int main(void) {
	std::string dir = GetApplicationDirectory();
	std::string cfgPath = dir + "res/Config/config.json";

	if (!LoadConfig(cfgPath.c_str())) {
		TraceLog(LOG_WARNING, "config.json 加载失败，用默认值");
	}

	int w = gCfg.value("window", json::object()).value("width", 800);
	int h = gCfg.value("window", json::object()).value("height", 450);
	InitWindow(w, h, "StupidDick");
	InitAudioDevice();

	std::string sfxPath = dir + "res/Audio/impact_raw.wav";
	Sound impact = LoadSound(sfxPath.c_str());
	TraceLog(LOG_INFO, "sound loaded: %d, frames: %u", (int)(impact.frameCount > 0), impact.frameCount);

	float sfxVolume = gCfg.value("audio", json::object()).value("sfxVolume", 1.0f);
	SetSoundVolume(impact, sfxVolume);

	// 热重载基准时间，必须在循环外
	std::filesystem::file_time_type lastWrite{};
	bool hasTime = false;
	try {
		if (std::filesystem::exists(cfgPath)) {
			lastWrite = std::filesystem::last_write_time(cfgPath);
			hasTime = true;
		}
	}
	catch (...) {}

	while (!WindowShouldClose()) {
		// ---- 热重载 ----
		try {
			if (std::filesystem::exists(cfgPath)) {
				auto now = std::filesystem::last_write_time(cfgPath);
				if (!hasTime || now != lastWrite) {
					lastWrite = now;
					hasTime = true;
					if (LoadConfig(cfgPath.c_str())) {
						sfxVolume = gCfg.value("audio", json::object()).value("sfxVolume", 1.0f);
						SetSoundVolume(impact, sfxVolume);
						TraceLog(LOG_INFO, "config reloaded, sfxVolume=%.2f", sfxVolume);
					}
				}
			}
		}
		catch (...) {}

		if (IsKeyPressed(KEY_SPACE)) PlaySound(impact);

		BeginDrawing();
		ClearBackground(RAYWHITE);
		const char* line1 = "CALL ME MASTER";
		const char* line2 = "SPACE = impact";
		int fontSize = 24;
		int cx = GetScreenWidth() / 2;
		DrawText(line1, cx - MeasureText(line1, fontSize) / 2, 190, fontSize, DARKGRAY);
		DrawText(line2, cx - MeasureText(line2, fontSize) / 2, 225, fontSize, DARKGRAY);
		EndDrawing();
	}

	UnloadSound(impact);
	CloseAudioDevice();
	CloseWindow();
	return 0;
}