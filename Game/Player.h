#pragma once
#include "sound/SoundSource.h"
class FireBall;	
class Player :public IGameObject
{
public:
	Player();
	~Player();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;
	//移動処理
	void Move();
	//回転処理。
	void Rotate();
	//ステート管理
	void ManageState();
	//アニメーション管理
	void PlayAnimation();
	const Vector3& GetPosition() const
	{
		return m_position;
	}
	//射撃処理
	void Shoot();

	void DamageTimer();

	void Teleport(const Vector3& newPos);

	void drop();	//落下処理

	void PlayRunSound(); //走る音再生


	ModelRender m_modelRender;
	Vector3 m_moveSpeed;	//移動速度
	CharacterController m_characterController;
	Vector3 m_position;
	Quaternion m_rotation;
	FireBall* m_fireBall = nullptr;
	FontRender m_itemCountFont;	//アイテム数表示用フォントレンダラー
	

	int m_playerState;
	int m_itemCount = 0;

	//アニメーションの再生
	enum EnAnimationClip {		//アニメーション
		enAnimationClip_Idle,	//立ち	
		enAnimationClip_Jump,	//ジャンプ
		enAnimationClip_Walk,	//歩く
		enAnimationClip_Run,	//走る
		enAnimationClip_Num,	//総数
	};
	AnimationClip m_animationClips[enAnimationClip_Num];	//アニメーションクリップの総数の配列

	int m_PlayerHP = 3;	//プレイヤーの体力

	float m_invincibleTimer = 0.0f;  // 無敵時間用
	bool m_isInvincible = false;
	float m_savePlayerPositionTimer = 0.0f; //落下用タイマー
	Vector3 m_lastSafePosition; //落下用セーブポイント
	bool m_wasOnGround = false; //着地していたかどうか
	int m_dropDeadHeight = 0; //落下死する高さ
	Quaternion m_rot;
	int killEnemyCount = 0; //倒した敵の数
	int EnemyCount = 11; //敵の総数
	SoundSource* m_runSound = nullptr; //走る音
	bool m_isPlayRunSound = false; //走る音再生中？
};

