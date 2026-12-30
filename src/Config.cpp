#include "Config.h"
#include "nlohmann/json.hpp"
#include <fstream>
#include <cstdio>

using json = nlohmann::json;

Config::Config(std::string path) : path_(std::move(path)) {}

bool Config::Load() {
	std::ifstream f(path_);
	if (!f.is_open()) {
		std::printf("[Config] cannot open %s\n", path_.c_str());
		return false;
	}
	try {
		json j = json::parse(f);
		auto& p = j.at("player");
		player_.moveSpeed = p.value("move_speed", player_.moveSpeed);
		player_.jumpHeight = p.value("jump_height", player_.jumpHeight);
		player_.gravity = p.value("gravity", player_.gravity);
		player_.dashCooldown = p.value("dash_cooldown", player_.dashCooldown);
		std::printf("[Config] loaded ok\n");
		return true;
	}
	catch (const std::exception& e) {
		std::printf("[Config] parse error: %s\n", e.what());
		return false;
	}
}

bool Config::Reload() { return Load(); }