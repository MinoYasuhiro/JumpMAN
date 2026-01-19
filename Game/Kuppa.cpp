#include "stdafx.h"
#include "Kuppa.h"
#include "Player.h"
#include "GameClear.h"
#include "BossGame.h"

Kuppa::Kuppa()
{
}

Kuppa::~Kuppa()
{
}

bool Kuppa::Start()
{
	m_modelRender.Init("Assets/modelData/sraimuBlue.tkm");
	m_position = Vector3(0.0f, 0.0f, 500.0f);
	m_modelRender.Update();

	m_player = FindGO<Player>("player");
	m_bossGame = FindGO<BossGame>("bossGame");

	m_charaCon.Init(
		20.0f,
		50.0f,
		m_position
	);

	m_timer = 0.0f;
	m_timerFlag = false;
	m_isStamp = false;

	// ★ ボス用追加
	m_stampCount = 0;
	m_isStunned = false;
	m_stunTimer = 0.0f;

	m_seePlayerDistance = 2000.0f;
	m_isClearWaiting = false;
	m_clearTimer = 0.0f;

	return true;
}

void Kuppa::Update()
{
	/*if (m_stampCount >= 5)
	{
		m_bossGame->m_isEnd = true;
		return;
	}*/

	// 完全死亡処理
	if (m_isStamp)
	{
		Death();
		return;
	}

	// つぶれ中（無敵）
	if (m_isStunned)
	{
		UpdateStun();
		m_modelRender.Update();
		return;
	}

	Chase();
	Rotation();
	ProcessCommonStateTransition();
	SearchPlayer();
	Stamp();
	AttackPlayer();

	m_modelRender.Update();
}

void Kuppa::Rotation()
{
	if (fabsf(m_moveSpeed.x) < 0.001f && fabsf(m_moveSpeed.z) < 0.001f)
	{
		return;
	}

	float angle = atan2(-m_moveSpeed.x, m_moveSpeed.z);
	m_rotation.SetRotationY(-angle);

	m_modelRender.SetRotation(m_rotation);

	m_forward = Vector3::AxisZ;
	m_rotation.Apply(m_forward);
}

void Kuppa::Chase()
{
	if (m_enemyState != enEnemyState_Chase)
	{
		return;
	}

	const float gravity = -1000.0f;
	if (!m_charaCon.IsOnGround())
	{
		m_moveSpeed.y += gravity;
	}
	else
	{
		m_moveSpeed.y = 0.0f;
	}

	m_position = m_charaCon.Execute(
		m_moveSpeed,
		g_gameTime->GetFrameDeltaTime()
	);

	m_modelRender.SetPosition(m_position);
}

const bool Kuppa::SearchPlayer() const
{
	if (m_isStamp || m_isStunned)
	{
		return false;
	}

	Vector3 diff = m_player->GetPosition() - m_position;
	if (diff.Length() <= m_seePlayerDistance)
	{
		return true;
	}
	return false;
}

void Kuppa::ProcessCommonStateTransition()
{
	if (!m_player) return;

	Vector3 diff = m_player->GetPosition() - m_position;

	if (SearchPlayer())
	{
		float distance = diff.Length();
		diff.Normalize();

		const float baseSpeed = 400.0f;
		const float maxSpeed = 800.0f;
		const float speedUpStartDistance = 300.0f;

		float t = (distance - speedUpStartDistance) / m_seePlayerDistance;

		// Clamp（0～1）
		if (t < 0.0f) t = 0.0f;
		if (t > 1.0f) t = 1.0f;

		float speed = baseSpeed + (maxSpeed - baseSpeed) * t;

		m_moveSpeed = diff * speed;
		m_enemyState = enEnemyState_Chase;
	}
	else
	{
		m_enemyState = enEnemyState_Idle;
		m_moveSpeed = Vector3::Zero;
	}
}

void Kuppa::Stamp()
{
	if (m_isStamp || m_isStunned) return;

	if (fabs(m_player->m_position.x - m_position.x) < 30.0f &&
		fabs(m_player->m_position.z - m_position.z) < 30.0f &&
		fabs(m_player->m_position.y - m_position.y) < 100.0f &&
		m_player->m_moveSpeed.y < 0.0f)
	{
		// プレイヤーを跳ねさせる
		m_player->m_moveSpeed.y = 800.0f;

		// ★ 踏まれた回数
		m_stampCount++;

		// ★ つぶれ状態
		m_isStunned = true;
		m_stunTimer = 0.0f;

		// スケール変更
		m_scale = Vector3(1.0f, 0.3f, 1.0f);
		m_modelRender.SetScale(m_scale);

		// SE
		SoundSource* se = NewGO<SoundSource>(0);
		se->Init(10);
		se->Play(false);

		// ★ 5回踏まれたら死亡
		if (m_stampCount >= 5)
		{
			m_timerFlag = true;
			m_isStamp = true;
		}
	}
}

void Kuppa::UpdateStun()
{
	m_stunTimer += g_gameTime->GetFrameDeltaTime();

	if (m_stunTimer >= m_stunTime)
	{
		// 元に戻す
		m_scale = Vector3(1.0f, 1.0f, 1.0f);
		m_modelRender.SetScale(m_scale);

		m_isStunned = false;
	}
}

void Kuppa::AttackPlayer()
{
	if (m_isStunned) return;
	if (m_player->m_isInvincible) return;

	Vector3 diff = m_player->GetPosition() - m_position;
	if (diff.LengthSq() <= 50.0f * 50.0f)
	{
		m_player->m_PlayerHP -= 1;
		m_player->m_isInvincible = true;

		SoundSource* se = NewGO<SoundSource>(0);
		se->Init(11);
		se->Play(false);
	}
}

void Kuppa::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}

void Kuppa::Death()
{
	// 初回だけ呼ばれる
	if (!m_isClearWaiting)
	{
		m_isClearWaiting = true;
		m_clearTimer = 0.0f;


		if (m_bossGame)
		{
			m_bossGame->m_isEnd = true;
		}
		// ここでSEや演出を入れてもOK
		// SoundSource* se = NewGO<SoundSource>(0);
		// se->Init(12);
		// se->Play(false);
	}

	m_clearTimer += g_gameTime->GetFrameDeltaTime();

	if (m_clearTimer >= 3.0f)
    {
        // ★ 1回だけ生成
        if (FindGO<GameClear>("gameclear") == nullptr)
        {
            NewGO<GameClear>(0, "gameclear");
        }


		// ボス削除
		
		DeleteGO(this);
	}
}