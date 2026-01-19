#pragma once
#include"sound/SoundSource.h"
class Title;
class GameClear :public IGameObject
{
	public:
	GameClear();
	~GameClear();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;
	SpriteRender m_spriteRender;
	Title* m_title = nullptr;
	SoundSource* m_gameClearBGM = nullptr;
};

