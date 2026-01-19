#include "stdafx.h"
#include "NextStage.h"
#include "sound/SoundEngine.h"
#include"sound/SoundSource.h"
#include "Player.h"
#include "BossStage.h"
#include "GameCamera.h"
#include "BossCamera.h"
#include "Kuppa.h"
#include "BossGame.h"

NextStage::NextStage()
{
}

NextStage::~NextStage()
{
	DeleteGO(m_soundSource);
}

bool NextStage::Start()
{

	m_spriteRender.Init("Assets/modelData/nextStage.DDS", 1920, 1080);
	m_soundSource = NewGO<SoundSource>(0);
	m_soundSource->Init(2);
	m_soundSource->SetVolume(0.2f);
	m_soundSource->Play(true);
	m_isMakeStage = false;



	return true;
}

void NextStage::Update()
{
	m_spriteRender.Update();
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		if(m_isMakeStage==false)
		{
			//ボスステージに移動する。
			m_bossGame = NewGO<BossGame>(0, "bossGame");
			m_isMakeStage = true;
		}
		
		SoundSource* se = NewGO<SoundSource>(0);
		se->Init(7);
		//se->SetVolume(3.5f);
		se->Play(false);

		DeleteGO(this);
	}
}

void NextStage::Render(RenderContext& rc)
{
	m_spriteRender.Draw(rc);
}
