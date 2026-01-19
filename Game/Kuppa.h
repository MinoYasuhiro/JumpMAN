#pragma once
class Player;
class GameClear;
class BossGame;
class Kuppa : public IGameObject
{

public:
	enum EnEnemyState {
		enEnemyState_Idle,	//待機
		enEnemyState_Chase, //追跡。
	};

public:
	Kuppa();
	~Kuppa();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;

	void Chase();	//追跡処理
	const bool SearchPlayer() const;
	const Vector3& GetPosition() const
	{
		return m_position;
	}
	void ProcessCommonStateTransition();
	void Rotation();
	void Stamp();	//踏みつけ処理
	void Death();
	void AttackPlayer();

	ModelRender					m_modelRender;
	EnEnemyState				m_enemyState = enEnemyState_Idle;			//エネミーステート
	Vector3						m_position;
	Vector3						m_moveSpeed;
	CharacterController			m_charaCon;
	Player* m_player = nullptr;
	Vector3						m_forward = Vector3::AxisZ;
	Quaternion					m_rotation;
	FontRender					m_fontRender;
	Vector3						m_scale;
	float m_timer = 0.0f;
	bool m_timerFlag;
	bool m_isStamp;
	float m_seePlayerDistance = 0.0f; //プレイヤーを認識する距離
	Vector3 m_pos;
	// ボス用
	int   m_stampCount;          // 踏まれた回数
	bool  m_isStunned;           // つぶれ中（無敵）
	float m_stunTimer;           // つぶれ時間
	const float m_stunTime = 2.0f; // つぶれ継続秒
	bool  m_isClearWaiting;
	float m_clearTimer;
	GameClear* m_gameClear = nullptr;
	BossGame* m_bossGame = nullptr;
	bool m_isClear;

	void UpdateStun();
};

