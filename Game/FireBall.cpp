#include "stdafx.h"
#include "FireBall.h"
#include "Player.h"
#include "Kuribo.h"

FireBall::FireBall()
{
}


FireBall::~FireBall()
{
}


bool FireBall::Start()
{
	m_modelRender.Init("Assets/modelData/sraimuR.tkm");

	// ★ 向いている方向（前方向）を取得
	m_moveSpeed = Vector3::AxisZ;
	m_rotation.Apply(m_moveSpeed);   // プレイヤーの回転を反映

	// 初期位置を少し前に出す
	m_position += m_moveSpeed * 50.0f;

	// 弾速
	m_moveSpeed *= 1200.0f;

	// 回転を反映
	m_modelRender.SetRotation(m_rotation);

	// コリジョン
	m_collisionObject = NewGO<CollisionObject>(0);
	m_collisionObject->CreateSphere(m_position, m_rotation, 100.0f);
	m_collisionObject->SetIsEnableAutoDelete(false);


	m_player = FindGO<Player>("player");

	return true;
}


void FireBall::Update()
{
	//座標を移動させる。
	m_position += m_moveSpeed * g_gameTime->GetFrameDeltaTime();
	//モデルの座標を更新する。
	m_modelRender.SetPosition(m_position);
	//コリジョンの座標を更新する。
	m_collisionObject->SetPosition(m_position);

	//タイマーを加算する。
	m_timer += g_gameTime->GetFrameDeltaTime();

	m_modelRender.Update();

	//たいーまが0.7f以上だったら
	//if (m_timer >= 0.7f)
	//{
	//	//m_player->m_fireBall = nullptr;
	//	////自分自身を削除する。
	//	//
	//	if (m_collisionObject)
	//	{
	//		nsK2Engine::CollisionObjectManager::GetInstance()->RemoveCollisionObject(m_collisionObject);
	//		DeleteGO(m_collisionObject);
	//		m_collisionObject = nullptr;
	//	}
	//	//DeleteGO(this);
	//	
	//	m_isShoot = true;  // Player側が削除するように伝える
	//	return;
	//}



}


void FireBall::OnCollision(CollisionObject* self, CollisionObject* other)
{
	// 当たったら消す（相手も消す）
	DeleteGO(this);
	DeleteGO(other);
}

void FireBall::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}
	
