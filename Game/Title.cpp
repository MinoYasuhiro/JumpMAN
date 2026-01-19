#include "stdafx.h"
#include "Title.h"
#include "Game.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"



Title::Title()
{

}


Title::~Title()
{
	DeleteGO(m_titleBGM);
}


bool Title::Start()
{
	m_spriteRender.Init("Assets/modelData/Title.DDS", 1920.0f, 1080.0f);

	g_soundEngine->ResistWaveFileBank(0,"Assets/sound/op.wav");
	m_titleBGM = NewGO<SoundSource>(0);
	m_titleBGM->Init(0);
	m_titleBGM->Play(true);


	//選択用の音を読み込む
	g_soundEngine->ResistWaveFileBank(6, "Assets/sound/sentaku.wav");
	
	return true;
}


void Title::Update()
{
	if(g_pad[0]->IsTrigger(enButtonA))
	{
		//タイトルからゲームシーンへ移動する。
		NewGO<Game>(0, "game");

		//タイトルを入力時に効果音を再生する。
		SoundSource* se = NewGO<SoundSource>(0);
		se->Init(6);
		//se->SetVolume(3.5f);
		se->Play(false);

		DeleteGO(this);
	}
}


void Title::Render(RenderContext& rc)
{
	m_spriteRender.Draw(rc);
}

