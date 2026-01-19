#include "stdafx.h"
#include "Game.h"
#include "Player.h"
#include "BackGround.h"
#include "GameCamera.h"
#include "Kuribo.h"
#include "Nokonoko.h"
#include"GameOver.h"
#include "Floor.h"
#include "BackGround2.h"
#include "BossGame.h"
#include "Goal.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"


Game::Game()
{

}


Game::~Game()
{
	DeleteGO(m_player);
	DeleteGO(m_backGround);
	DeleteGO(m_gameCamera);
	DeleteGO(m_kuribo);
	DeleteGO(m_kuribo1);
	DeleteGO(m_kuribo2);
	DeleteGO(m_nokonoko);
	DeleteGO(m_floor);
	DeleteGO(m_skyCube);
	for (auto k : m_kuribos) {
		DeleteGO(k);
	}
	for (auto k : m_nokonokos) {
		DeleteGO(k);
	}
	DeleteGO(m_bgm);
}


bool Game::Start()
{
	m_player = NewGO<Player>(0, "player");

	m_backGround = NewGO<BackGround>(0, "backGround");
	
	m_gameCamera = NewGO<GameCamera>(0, "gameCamera");

	//ゲーム中のBGMの読み込みと再生	
	g_soundEngine->ResistWaveFileBank(8, "Assets/sound/playBGM.wav");
	g_soundEngine->ResistWaveFileBank(2, "Assets/sound/gamekuria.wav");
	g_soundEngine->ResistWaveFileBank(7, "Assets/sound/sentaku.wav");


	m_spriteRender.Init("Assets/modelData/RedHP.DDS", 1000, 300);
	m_spriteRender2.Init("Assets/modelData/YellowHP.DDS", 1000, 300);
	m_spriteRender3.Init("Assets/modelData/GreenHP.DDS", 1000, 300);
	m_spriteRender.SetPosition(Vector3(-580.0f, -420.0f, 0.0f));
	m_spriteRender2.SetPosition(Vector3(-580.0f, -420.0f, 0.0f));
	m_spriteRender3.SetPosition(Vector3(-580.0f, -420.0f, 0.0f));


	m_bgm = NewGO<SoundSource>(0);
	m_bgm->Init(8);
	m_bgm->SetVolume(0.2f);
	m_bgm->Play(true);

	//m_kuribo = NewGO<Kuribo>(0, "kuribo");
	


	Kuribo* kuribo2 = NewGO<Kuribo>(0, "kuribo");
	kuribo2->m_position = Vector3(200.0f, 100.0f, 1200.0f);
	m_kuribos.push_back(kuribo2);

	Kuribo* kuribo3 = NewGO<Kuribo>(0, "kuribo");
	kuribo3->m_position = Vector3(-2975.0f, 100.0f, 860.0f);	//ノコノコ用
	m_kuribos.push_back(kuribo3);

	Kuribo* kuribo4 = NewGO<Kuribo>(0, "kuribo");
	kuribo4->m_position = Vector3(-5040.0f, 820.0f, 790.0f);
	m_kuribos.push_back(kuribo4);

	Kuribo* kuribo5 = NewGO<Kuribo>(0, "kuribo");
	kuribo5->m_position = Vector3(-6400.0f,820.0f,720.0f);
	m_kuribos.push_back(kuribo5);

	Kuribo* kuribo6 = NewGO<Kuribo>(0, "kuribo");
	kuribo6->m_position = Vector3(-8200.0f,820.0f,800.0f);
	m_kuribos.push_back(kuribo6);

	Kuribo* kuribo7 = NewGO<Kuribo>(0, "kuribo");
	kuribo7->m_position = Vector3(-11500.0f,820.0f,530.0f);
	m_kuribos.push_back(kuribo7);	

	Kuribo* kuribo8 = NewGO<Kuribo>(0, "kuribo");
	kuribo8->m_position = Vector3(-13200.0f,1400.0f,550.0f);
	m_kuribos.push_back(kuribo8);	

	//Kuribo* kuribo9 = NewGO<Kuribo>(0, "kuribo");
	//kuribo9->m_position = Vector3(-13500.0f,2000.0f,1300.0f);	//ノコノコを入れる予定。
	//m_kuribos.push_back(kuribo9);

	Kuribo* kuribo10 = NewGO<Kuribo>(0, "kuribo");
	kuribo10->m_position = Vector3(-15300.0f, 2000.0f, 2000.0f);
	m_kuribos.push_back(kuribo10);	

	Kuribo* kuribo11 = NewGO<Kuribo>(0, "kuribo");
	kuribo11->m_position = Vector3(-15800.0f, 2000.0f, 2400.0f);
	m_kuribos.push_back(kuribo11);

	Kuribo* kuribo12 = NewGO<Kuribo>(0, "kuribo");
	kuribo12->m_position = Vector3(-14800.0f, 2050.0f, 2400.0f);
	m_kuribos.push_back(kuribo12);


	Nokonoko* nokonoko = NewGO<Nokonoko>(0, "nokonoko");
	nokonoko->m_position = Vector3(-13500.0f, 2000.0f, 1300.0f);	//ノコノコを入れる予定。
	m_nokonokos.push_back(nokonoko);

	/*m_kuribo->m_position.y += 50.0f;
	m_kuribo->m_modelRender.SetPosition(m_kuribo->m_position);
	m_kuribo->m_modelRender.Update();*/

	//m_kuribo1 = NewGO<Kuribo>(0, "kuribo");
	//m_kuribo2 = NewGO<Kuribo>(0, "kuribo");

	//m_nokonoko = NewGO<Nokonoko>(0, "nokonoko");



	m_floor = NewGO<Floor>(0, "floor");

	m_player = FindGO<Player>("player");

	m_timeLeft = 120.0f; //制限時間を120秒に設定。
	m_timer = 120.0f;

	m_skyCube = NewGO<SkyCube>(0, "skycube");
	
	m_skyCube->SetScale(800.0f);
	m_skyCube->SetType(enSkyCubeType_Grass);

	g_renderingEngine->SetAmbientByIBLTexture(m_skyCube->GetTextureFilePath(), 1.0f); //1.0のところがオブジェクトに与える光の強さ。
	g_renderingEngine->SetCascadeNearAreaRates(0.01f, 0.1f, 0.5f);

	m_timerRender.Init("Assets/modelData/0.DDS", 300, 300);
	m_timerRender1.Init("Assets/modelData/1.DDS", 300, 300);
	m_timerRender2.Init("Assets/modelData/2.DDS", 300, 300);
	m_timerRender3.Init("Assets/modelData/3.DDS", 300, 300);
	m_timerRender4.Init("Assets/modelData/4.DDS", 300, 300);
	m_timerRender5.Init("Assets/modelData/5.DDS", 300, 300);
	m_timerRender6.Init("Assets/modelData/6.DDS", 300, 300);
	m_timerRender7.Init("Assets/modelData/7.DDS", 300, 300);
	m_timerRender8.Init("Assets/modelData/8.DDS", 300, 300);
	m_timerRender9.Init("Assets/modelData/9.DDS", 300, 300);
	m_timerRender10.Init("Assets/modelData/10.DDS", 300, 300);
	m_timerRender11.Init("Assets/modelData/11.DDS", 300, 300);
	m_timerRender12.Init("Assets/modelData/12.DDS", 300, 300);

	timerPos = Vector3(800.0f, 380.0f, 0.0f);

	m_goal = FindGO<Goal>("goal");
	
	

	return true;
}

	void Game::Update()
	{
		// デバッグ用：ボス戦へ移行
		if(g_pad[0]->IsTrigger(enButtonX))
		{
			m_bossGame = NewGO<BossGame>(0, "bossGame");
			DeleteGO(this);
		}

		if (m_backGround2 == nullptr) {
			m_backGround2 = FindGO<BackGround2>("backGround2");
		}

		// ★ プレイヤー死亡処理
		if (m_player && m_player->m_PlayerHP <= 0)
		{
			m_player->m_isPlayRunSound = false; //走る音停止

			// ゴール削除（安全）
			if (m_goal != nullptr) {
				m_goal->isGoalEnd = true;
				DeleteGO(m_goal);
				m_goal = nullptr;
			}

			// GameOver 表示
			if (m_gameOver == nullptr)
			{
				m_gameOver = NewGO<GameOver>(0, "gameOver");
			}

			// BackGround2 削除
			if (m_backGround2 != nullptr)
			{
				DeleteGO(m_backGround2);
				m_backGround2 = nullptr;
			}

			// プレイヤー削除
			DeleteGO(m_player);
			m_player = nullptr;

			m_isEnd = true;
		}

		// ★ ゲーム終了したら Game 自体を削除
		if (m_isEnd)
		{
			return;
		}

		// ★ sky の移動（player がいれば）
		if (m_player)
		{
			m_skyCube->SetPosition(m_player->m_position);
		}

		Timer();

		if (m_floor && m_floor->EnemyCreate == 1)
		{
			m_floor->EnemyCreate = 2;

			Kuribo* kuribo13 = NewGO<Kuribo>(0, "kuribo");
			kuribo13->m_position = Vector3(-16759.0f, -6873.0f, 2237.0f);
			m_kuribos.push_back(kuribo13);

			Kuribo* kuribo14 = NewGO<Kuribo>(0, "kuribo");
			kuribo14->m_position = Vector3(-16759.0f, -6873.0f, 3120.0f);	//ノコノコ用
			m_kuribos.push_back(kuribo14);

			Kuribo* kuribo15 = NewGO<Kuribo>(0, "kuribo");
			kuribo15->m_position = Vector3(-16738.0f, -6873.0f,4070.0f);
			m_kuribos.push_back(kuribo15);

			Kuribo* kuribo16 = NewGO<Kuribo>(0, "kuribo");
			kuribo16->m_position = Vector3(-25295.0f, -6864.0f, 3095.0f);
			m_kuribos.push_back(kuribo16);

			Kuribo* kuribo17 = NewGO<Kuribo>(0, "kuribo");
			kuribo17->m_position = Vector3(-26518.0f,-6864.0f, 2395.0f);
			m_kuribos.push_back(kuribo17);

			Kuribo* kuribo18 = NewGO<Kuribo>(0, "kuribo");
			kuribo18->m_position = Vector3(-26518.0f, -6864.0f, 4212.0f);
			m_kuribos.push_back(kuribo18);

			Kuribo* kuribo19 = NewGO<Kuribo>(0, "kuribo");
			kuribo19->m_position = Vector3(-36953.0f, -6855.0f, 2507.0f);
			m_kuribos.push_back(kuribo19);

			Kuribo* kuribo20 = NewGO<Kuribo>(0, "kuribo");
			kuribo20->m_position = Vector3(-36945.0f, -6855.0f, 3882.0f);	//ノコノコを入れる予定。
			m_kuribos.push_back(kuribo20);

			Kuribo* kuribo21 = NewGO<Kuribo>(0, "kuribo");
			kuribo21->m_position = Vector3(-38306.0f, -6864.0f, 3131.0f);
			m_kuribos.push_back(kuribo21);

			Kuribo* kuribo22 = NewGO<Kuribo>(0, "kuribo");
			kuribo22->m_position = Vector3(-397931.0f, -6274.0f, 3103.0f);
			m_kuribos.push_back(kuribo22);

			Kuribo* kuribo23 = NewGO<Kuribo>(0, "kuribo");
			kuribo23->m_position = Vector3(-40978.0f, -5683.0f, 3079.0f);
			m_kuribos.push_back(kuribo23);

			
		}

	}


void Game::Render(RenderContext& rc)
{
	if (m_player == nullptr) {
		return;
	}

	switch (m_player->m_PlayerHP)
	{
	case 1:
		m_spriteRender.Update();
		m_spriteRender.Draw(rc);
		break;
	case 2:
		m_spriteRender2.Update();
		m_spriteRender2.Draw(rc);
		break;
	case 3:
		m_spriteRender3.Update();
		m_spriteRender3.Draw(rc);
		break;
	default:
		break;
	}

	////プレイヤーの座標を表示する。
	////表示する座標を設定する。
	//m_fontRender.SetPosition({ -600.0f,100.0f,0.0f });
	////表示する色を設定する。
	//m_fontRender.SetColor(g_vec4White);
	////プレイヤーの座標を取得
	//Vector3 pos = m_player->GetPosition();
	////座標を文字列に変換
	//wchar_t buf[128];
	//swprintf(buf, 128, L"Player Pos: X=%.1f Y=%.1f Z=%.1f", pos.x, pos.y, pos.z);
	////テキストをセット
	//m_fontRender.SetText(buf);
	////フォントを描画
	//m_fontRender.Draw(rc);

	////制限時間
	//int minute = (int)m_timer / 60;
	//int sec = (int)m_timer % 60;
	//m_timer -= g_gameTime->GetFrameDeltaTime();

	////制限時間のテキスト。
	//wchar_t text[256];
	//swprintf_s(text, 256, L"%02d:%02d", minute, sec);
	////文字のセット
	//m_timeFontRender.SetText(text);
	////文字の座標。
	//m_timeFontRender.SetPosition(400.0f, 300.0f, 0.0f);
	////文字の大きさ。
	//m_timeFontRender.SetScale(2.0f);
	////文字の色
	//m_timeFontRender.SetColor(g_vec4Black);
	//m_timeFontRender.Draw(rc);

	if (m_floor && m_floor->m_stageNumber == 0)
	{


		if (m_player->killEnemyCount == 11)
		{
			//「ゴールに走れ!!!!!」を表示する
			m_EnemyCountRender.SetPosition({ -900.0f,500.0f,0.0f });
			m_EnemyCountRender.SetColor(g_vec4Black);
			m_EnemyCountRender.SetText(L"ゴールに走れ!!!!!");
			m_EnemyCountRender.Draw(rc);
		}
		else
		{
			//敵の残り数表示
			m_EnemyCountRender.SetPosition({ -900.0f,500.0f,0.0f });
			m_EnemyCountRender.SetColor(g_vec4Black);

			wchar_t enemyText[256];
			swprintf_s(enemyText, 256, L"Enemy Count: %d", m_player->EnemyCount);

			m_EnemyCountRender.SetText(enemyText);
			m_EnemyCountRender.Draw(rc);
		}
	}
	 

	switch (m_timerIndex) {
	case 12:
		m_timerRender.SetPosition(timerPos);
		m_timerRender.Update();
		m_timerRender.Draw(rc);
		break;
	case 11:
		m_timerRender.SetPosition(timerPos);
		m_timerRender.Update();
		m_timerRender.Draw(rc);
		break;

	case 10:
		m_timerRender1.SetPosition(timerPos);
		m_timerRender1.Update();
		m_timerRender1.Draw(rc);
		break;

	case 9:
		m_timerRender2.SetPosition(timerPos);
		m_timerRender2.Update();
		m_timerRender2.Draw(rc);
		break;

	case 8:
		m_timerRender3.SetPosition(timerPos);
		m_timerRender3.Update();
		m_timerRender3.Draw(rc);
		break;

	case 7:
		m_timerRender4.SetPosition(timerPos);
		m_timerRender4.Update();
		m_timerRender4.Draw(rc);
		break;

	case 6:
		m_timerRender5.SetPosition(timerPos);
		m_timerRender5.Update();
		m_timerRender5.Draw(rc);
		break;

	case 5:
		m_timerRender6.SetPosition(timerPos);
		m_timerRender6.Update();
		m_timerRender6.Draw(rc);
		break;

	case 4:
		m_timerRender7.SetPosition(timerPos);
		m_timerRender7.Update();
		m_timerRender7.Draw(rc);
		break;

	case 3:
		m_timerRender8.SetPosition(timerPos);
		m_timerRender8.Update();
		m_timerRender8.Draw(rc);
		break;

	case 2:
		m_timerRender9.SetPosition(timerPos);
		m_timerRender9.Update();
		m_timerRender9.Draw(rc);
		break;

	case 1:
		m_timerRender10.SetPosition(timerPos);
		m_timerRender10.Update();
		m_timerRender10.Draw(rc);
		break;

	case 0:
		m_timerRender11.SetPosition(timerPos);
		m_timerRender11.Update();
		m_timerRender11.Draw(rc);
		break;
	}
}





void Game::Timer()
{
		// 残り時間（秒） 120 → 0;

	m_timeLeft -= g_gameTime->GetFrameDeltaTime();

	 timeSec = (int)m_timeLeft;  // 秒を整数化

	 m_timerIndex = timeSec / 10;
	 if (m_timerIndex < 0) m_timerIndex = 0;
	 if (m_timerIndex > 12) m_timerIndex = 12;

	if (timeSec <= 0)
	{
		//m_timerRender12.SetPosition(timerPos);
		//m_timerRender12.Update();
		//m_timerRender12.Draw(rc);

		//時間切れの処理
		if (m_gameOver == nullptr)
		{
			m_gameOver = NewGO<GameOver>(0, "gameOver");
		}

		if(m_goal != nullptr) {
			m_goal->isGoalEnd = true;
		}
		m_isEnd = true;  // Game が終わる
		return;
	}

	
}

void Game::Enemy()
{
	////敵生成処理	プレイヤーのｘ座標を取得して、一定距離ごとに値を変更する。
	//if (m_player->m_position.x >= )
	//{

	//}

	////上のif文で取得した値を利用して敵を生成する。
	//switch (EnemyCount)
	//{
	//case 0:

	//}
}



