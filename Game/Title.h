#pragma once
#include "sound/SoundSource.h"
class Game;
class Title : public IGameObject
{
	public:
	Title();
	~Title();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;
	SpriteRender m_spriteRender;
	SoundSource* m_titleBGM = nullptr;
};

