#include "raylib.h"
#include "fmod_studio.hpp"
#include "fmod_errors.h"
#include <cstdio>
#include <string>
#include "nlohmann/json.hpp"

using json = nlohmann::json;
static FMOD::Studio::System* gSystem = nullptr;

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

static bool CheckFMOD(FMOD_RESULT r, const char* what) {
	if (r != FMOD_OK) {
		printf("[FMOD] %s failed: %d (%s)\n", what, (int)r, FMOD_ErrorString(r));
		return false;
	}
	return true;
}

static void PlayEvent(const char* path) {
	FMOD::Studio::EventDescription* desc = nullptr;
	if (!CheckFMOD(gSystem->getEvent(path, &desc), "getEvent")) return;

	FMOD::Studio::EventInstance* inst = nullptr;
	if (!CheckFMOD(desc->createInstance(&inst), "createInstance")) return;

	inst->start();
	inst->release();
}

int main(void) {
	InitWindow(800, 450, "StupidDick");

	if (!CheckFMOD(FMOD::Studio::System::create(&gSystem), "System::create")) return 1;
	if (!CheckFMOD(gSystem->initialize(256, FMOD_STUDIO_INIT_NORMAL, FMOD_INIT_NORMAL, nullptr), "initialize")) return 1;

	unsigned int ver = 0;
	FMOD::System* core = nullptr;
	gSystem->getCoreSystem(&core);
	core->getVersion(&ver);
	printf("FMOD DLL version: %u, Header FMOD_VERSION: %u\n", ver, FMOD_VERSION);

	std::string exeDir = GetApplicationDirectory();
	for (char& c : exeDir) if (c == '\\') c = '/';
	printf("Bank Directory: %s\n", exeDir.c_str());

	CheckFMOD(gSystem->loadBankFile((exeDir + "Master.strings.bank").c_str(), FMOD_STUDIO_LOAD_BANK_NORMAL, nullptr), "load Master.strings.bank");
	CheckFMOD(gSystem->loadBankFile((exeDir + "Master.bank").c_str(), FMOD_STUDIO_LOAD_BANK_NORMAL, nullptr), "load Master.bank");
	CheckFMOD(gSystem->loadBankFile((exeDir + "SFX.bank").c_str(), FMOD_STUDIO_LOAD_BANK_NORMAL, nullptr), "load SFX.bank");

	while (!WindowShouldClose()) {
		gSystem->update();
		if (IsKeyPressed(KEY_SPACE)) PlayEvent("event:/SFX/impact_raw");
		BeginDrawing();
		ClearBackground(RAYWHITE);
		DrawText("Press SPACE to play impact_raw", 130, 210, 24, DARKGRAY);
		EndDrawing();
	}
	gSystem->release();
	CloseWindow();
	return 0;
}