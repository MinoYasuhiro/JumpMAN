#pragma once
#include "sound/SoundSource.h"

class BossStage;
class BossCamera;
class Kuppa;
class Player;
class GameOver;
class GameClear;
class BossGame : public IGameObject
{
	public:
	BossGame();
	~BossGame();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;
	ModelRender m_modelRender;	//ステージ上
	PhysicsStaticObject m_physicsStaticObject;
	Quaternion m_rotation;
	ModelRender m_modelRender1;	//透明床
	ModelRender m_modelRender2;
	bool stageMakeState = false;
	SpriteRender m_spriteRender;	//HP
	SpriteRender m_spriteRender2;	//HP
	SpriteRender m_spriteRender3;	//HP
	Player* m_player = nullptr;
	BossStage* m_bossStage = nullptr;
	BossCamera* m_bossCamera = nullptr;
	Kuppa* m_kuppa = nullptr;
	GameOver* m_gameOver = nullptr;
	bool m_isEnd = false;
	SoundSource* m_bgm;
	GameClear* m_gameClear;
};

