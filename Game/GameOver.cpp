#include "stdafx.h"
#include "GameOver.h"
#include "Title.h"
#include"sound/SoundEngine.h"
#include"sound/SoundSource.h"

GameOver::GameOver()
{
}


GameOver::~GameOver()
{
	DeleteGO(m_gameOverBGM);
}


bool GameOver::Start()
{
	m_spriteRender.Init("Assets/modelData/GameOver.DDS", 1920, 1080);

	g_soundEngine->ResistWaveFileBank(1, "Assets/sound/gameover.wav");
	m_gameOverBGM = NewGO<SoundSource>(0);
	m_gameOverBGM->Init(1);
	m_gameOverBGM->Play(true);

	g_soundEngine->ResistWaveFileBank(7, "Assets/sound/sentaku.wav");

	return true;
}


void GameOver::Update()
{
	m_spriteRender.Update();
	if(g_pad[0]->IsTrigger(enButtonA))
	{
		//タイトルからゲームシーンへ移動する。
		NewGO<Title>(0, "title");

		SoundSource* se = NewGO<SoundSource>(0);
		se->Init(7);
		//se->SetVolume(3.5f);
		se->Play(false);

		DeleteGO(this);
	}
}


void GameOver::Render(RenderContext& rc)
{
	m_spriteRender.Draw(rc);
}

