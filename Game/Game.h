#pragma once
#include "sound/SoundSource.h"
#include "Level3DRender/LevelRender.h"

class Player;
class BackGround;
class GameCamera;
class Kuribo;
class Nokonoko;
class Kuppa;
class GameOver;
class Floor;
class BackGround2;
class Goal;
class BossGame;
class Game : public IGameObject
{
public:
	Game();
	~Game();
	bool Start();
	void Update();
	void Render(RenderContext& rc);
	void Enemy(); //敵生成処理

	void Timer();	//タイマー処理
	

	bool m_isEnd = false; //ゲームクリアフラグ
private:
	ModelRender m_modelRender;
	Vector3 m_pos;
	Player* m_player = nullptr;
	BackGround* m_backGround = nullptr;
	GameCamera* m_gameCamera = nullptr;
	Kuribo* m_kuribo = nullptr;
	Kuribo* m_kuribo1 = nullptr;
	Kuribo* m_kuribo2 = nullptr;
	Nokonoko* m_nokonoko = nullptr;
	GameOver* m_gameOver = nullptr;
	BackGround2* m_backGround2 = nullptr;
	Floor* m_floor = nullptr;
	float m_timeLeft = 0.0f;
	float m_timer = 0.0f;
	int m_stageState = 0; //ステージ状態管理用変数
	Goal* m_goal = nullptr;	
	SkyCube* m_skyCube = nullptr;
	int EnemyCount = 0; //敵生成数管理用変数
	int m_createStage = 0;
	int m_timerIndex = 0;

	std::vector<Kuribo*> m_kuribos;
	std::vector<Nokonoko*> m_nokonokos;
	

	Vector3 timerPos;
	int timeSec;
	int index;

	FontRender m_timeFontRender;	//タイム表示用フォントレンダラー
	SpriteRender m_spriteRender;	//体力表示用スプライトレンダラー
	SpriteRender m_spriteRender2;	//体力表示用スプライトレンダラー
	SpriteRender m_spriteRender3;	//体力表示用スプライトレンダラー
	FontRender m_fontRender;		//座標表示用フォントレンダラー
	SpriteRender m_timerRender;		//タイマー表示用スプライトレンダラー
	SpriteRender m_timerRender1;		//タイマー表示用スプライトレンダラー
	SpriteRender m_timerRender2;		//タイマー表示用スプライトレンダラー
	SpriteRender m_timerRender3;		//タイマー表示用スプライトレンダラー
	SpriteRender m_timerRender4;		//タイマー表示用スプライトレンダラー
	SpriteRender m_timerRender5;		//タイマー表示用スプライトレンダラー
	SpriteRender m_timerRender6;		//タイマー表示用スプライトレンダラー
	SpriteRender m_timerRender7;		//タイマー表示用スプライトレンダラー
	SpriteRender m_timerRender8;		//タイマー表示用スプライトレンダラー
	SpriteRender m_timerRender9;		//タイマー表示用スプライトレンダラー
	SpriteRender m_timerRender10;		//タイマー表示用スプライトレンダラー
	SpriteRender m_timerRender11;		//タイマー表示用スプライトレンダラー
	SpriteRender m_timerRender12;		//タイマー表示用スプライトレンダラー
	SpriteRender m_timerRender13;		//タイマー表示用スプライトレンダラー

	FontRender m_EnemyCountRender; //敵数表示用フォントレンダラー
	SoundSource*m_bgm; //BGM
	BossGame* m_bossGame = nullptr;

};

