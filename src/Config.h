#pragma once
#include <string>

struct PlayerConfig {
	float moveSpeed = 320.0f;
	float jumpHeight = 380.0f;
	float gravity = 1400.0f;
	float dashCooldown = 0.40f;
};

class Config {
public:
	explicit Config(std::string path);
	bool Load();
	bool Reload();
	const PlayerConfig& player() const { return player_; }
private:
	std::string path_;
	PlayerConfig player_;
};