#include "stdafx.h"
#include "GameClear.h"
#include"Title.h"
#include "sound/SoundEngine.h"
#include"sound/SoundSource.h"

GameClear::GameClear()
{
}

GameClear::~GameClear()
{
	DeleteGO(m_gameClearBGM);
}

bool GameClear::Start()
{

	m_spriteRender.Init("Assets/modelData/gameClear.DDS", 1920, 1080);

	g_soundEngine->ResistWaveFileBank(2, "Assets/sound/gamekuria.wav");
	m_gameClearBGM = NewGO<SoundSource>(0);
	m_gameClearBGM->Init(2);
	m_gameClearBGM->Play(true);

	

	return true;
}

void GameClear::Update()
{
	m_spriteRender.Update();
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		//タイトルからゲームシーンへ移動する。
		m_title = NewGO<Title>(0, "title");

		SoundSource* se = NewGO<SoundSource>(0);
		se->Init(7);
		//se->SetVolume(3.5f);
		se->Play(false);

		DeleteGO(this);
	}
}

void GameClear::Render(RenderContext& rc)
{
	m_spriteRender.Draw(rc);
}
