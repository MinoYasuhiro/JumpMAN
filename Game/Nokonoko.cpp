#include "stdafx.h"
#include "Nokonoko.h"
#include "Player.h"
#include "Item.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"

Nokonoko::Nokonoko(){}


Nokonoko::~Nokonoko(){}


bool Nokonoko::Start()
{
	m_modelRender.Init("Assets/modelData/sraimuREd.tkm");

	m_item = FindGO<Item>("item");

	m_player = FindGO<Player>("player");

	m_charaCon.Init(
		20.0f,
		50.0f,
		m_position
	);


	return true;
}


void Nokonoko::Update()
{
	Chase();

	Rotation();

	ProcessCommonStateTransition();

	SearchPlayer();

	Stamp();

	AttackPlayer();

	m_modelRender.Update();
}


void Nokonoko::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}


void Nokonoko::Rotation()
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


void Nokonoko::Chase()
{
	if (m_enemyState != enEnemyState_Chase)
	{
		return;
	}

	/*if (m_charaCon.IsOnGround()) {
		m_moveSpeed.y = 0.0f;
	}*/

	const float gravity = -1000.0f;
	if (!m_charaCon.IsOnGround())
	{
		m_moveSpeed.y += gravity;
	}
	else {
		m_moveSpeed.y = 0.0f;
	}

	m_position = m_charaCon.Execute(m_moveSpeed, g_gameTime->GetFrameDeltaTime());

	Vector3 modelPosition = m_position;
	m_modelRender.SetPosition(modelPosition);
}


const bool Nokonoko::SearchPlayer() const
{
	Vector3 diff = m_player->GetPosition() - m_position;

	//プレイヤーにある程度近かったら
	if (diff.LengthSq() <= 700.0 * 700.0f)
	{
		return true;
	}
	//プレイヤーを見つけられなかった。
	return false;
}


void Nokonoko::ProcessCommonStateTransition()
{
	Vector3 diff = m_player->GetPosition() - m_position;

	//プレイヤーを見つけたら
	if (SearchPlayer() == true)
	{
		//ベクトルを正規化する。
		diff.Normalize();
		//移動速度を設定する。
		m_moveSpeed = diff * 400.0f;

		m_enemyState = enEnemyState_Chase;
	}

	else
	{
		m_enemyState = enEnemyState_Idle;
	}

}


	void Nokonoko::Stamp()
	{
		//プレイヤーのｘ座標とｚ座標がエネミーと近く、ｙ座標はエネミーより高く、プレイヤーが下方向に移動しているとき
		if (fabs(m_player->m_position.x - m_position.x) < 30.0f and	//fabsは絶対値を取る。
			fabs(m_player->m_position.z - m_position.z) < 30.0f and
			fabs(m_player->m_position.y - m_position.y) < 100.0f and
			m_player->m_moveSpeed.y < 0.0f)
		{
			//踏みつけたことにより跳ねる。
			m_player->m_moveSpeed.y = 800.0f;

			m_player->m_modelRender.Update();

			m_item = NewGO<Item>(0, "item");

			m_item->m_position = m_position;

			m_charaCon.RemoveRigidBoby();
			m_charaCon.SetPosition(Vector3{ 0.0f, -10000.0f, 0.0f });

			m_player->killEnemyCount += 1;

			m_player->EnemyCount -= 1;

			SoundSource* se = NewGO<SoundSource>(0);
			se->Init(10);
			//se->SetVolume(3.5f);
			se->Play(false);

			//deleteする
			DeleteGO(this);
		}

	}


	void Nokonoko::AttackPlayer()
	{
		if (m_player->m_isInvincible) return; // 無敵中なら無視

		Vector3 diff = m_player->GetPosition() - m_position;

		if(diff.LengthSq() <= 50.0f * 50.0f)
		{
			//プレイヤーにダメージを与える。
			m_player->m_PlayerHP -= 1;
			//攻撃した後、少しの間無敵にする処理を入れると良い。
			m_player->m_isInvincible = true;

			SoundSource* se = NewGO<SoundSource>(0);
			se->Init(11);
			//se->SetVolume(3.5f);
			se->Play(false);
		}
	}

