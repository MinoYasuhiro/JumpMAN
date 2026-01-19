#include "stdafx.h"
#include "BossGame.h"
#include "Player.h"
#include "BossStage.h"
#include "BossCamera.h"
#include "Kuppa.h"
#include "GameOver.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"
#include "GameClear.h"

BossGame::BossGame()
{

}

BossGame::~BossGame()
{
	DeleteGO(m_bossStage);
	DeleteGO(m_player);
	DeleteGO(m_bossCamera);
	DeleteGO(m_kuppa);
	DeleteGO(m_bgm);
}

bool BossGame::Start()
{
	m_bossStage = NewGO<BossStage>(0, "bossStage");
	m_player = NewGO<Player>(0, "player");
	m_bossCamera = NewGO<BossCamera>(0, "bossCamera");
	m_kuppa = NewGO<Kuppa>(0, "kuppa");
	m_bgm = NewGO<SoundSource>(0);
	m_bgm->Init(8);
	m_bgm->SetVolume(0.2f);
	m_bgm->Play(true);


	m_spriteRender.Init("Assets/modelData/RedHP.DDS", 1000, 300);
	m_spriteRender2.Init("Assets/modelData/YellowHP.DDS", 1000, 300);
	m_spriteRender3.Init("Assets/modelData/GreenHP.DDS", 1000, 300);

	return true;
}

void BossGame::Update()
{
	// ★ プレイヤー死亡処理
	if (m_player && m_player->m_PlayerHP <= 0)
	{
		m_player->m_isPlayRunSound = false; //走る音停止

		// GameOver 表示
		if (m_gameOver == nullptr)
		{
			m_gameOver = NewGO<GameOver>(0, "gameOver");
		}

		// BackGround2 削除
		if (m_bossStage != nullptr)
		{
			DeleteGO(m_bossStage);
			m_bossStage = nullptr;
		}

		// プレイヤー削除
		DeleteGO(m_player);
		m_player = nullptr;

		m_isEnd = true;
	}

	// ★ ゲーム終了したら Game 自体を削除
	if (m_isEnd)
	{
		m_gameClear = NewGO<GameClear>(0, "gameClear");
		DeleteGO(this);
		return;
	}
}

void BossGame::Render(RenderContext& rc)
{
	switch (m_player->m_PlayerHP)
	{
	case 1:
		m_spriteRender.SetPosition(Vector3(-580.0f, -420.0f, 0.0f));
		m_spriteRender.Update();
		m_spriteRender.Draw(rc);
		break;
	case 2:
		m_spriteRender2.SetPosition(Vector3(-580.0f, -420.0f, 0.0f));
		m_spriteRender2.Update();
		m_spriteRender2.Draw(rc);
		break;
	case 3:
		m_spriteRender3.SetPosition(Vector3(-580.0f, -420.0f, 0.0f));
		m_spriteRender3.Update();
		m_spriteRender3.Draw(rc);
		break;
	default:
		break;
	}
}

