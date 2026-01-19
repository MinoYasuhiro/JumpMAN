#pragma once
#include "sound/SoundSource.h"
class Player;
class BossStage;
class GameCamera;
class BossCamera;
class Kuppa;
class BossGame;
class NextStage : public IGameObject

{
	public:
	NextStage();
	~NextStage();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;
	ModelRender m_modelRender;
	Vector3 m_position;
	Quaternion m_rotation;
	float m_timer = 0.0f;
	bool m_isNext = false;
	SpriteRender m_spriteRender;
	SoundSource*m_soundSource;
	bool m_isMakeStage = false;
	Player* m_player = nullptr;
	BossStage* m_bossStage = nullptr;
	GameCamera* m_gameCamera = nullptr;
	BossCamera* m_BossCamera = nullptr;
	Kuppa* m_kuppa = nullptr;
	BossGame* m_bossGame = nullptr;
};


