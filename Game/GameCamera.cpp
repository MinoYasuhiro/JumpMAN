#include "stdafx.h"
#include "GameCamera.h"
#include "Player.h"

GameCamera::GameCamera()
{

}


GameCamera::~GameCamera()
{

}


bool GameCamera::Start()
{
	m_toCameraPos.Set(0.0f, 750.0f, -1200.0f);

	m_player = FindGO<Player>("player");

	g_camera3D->SetNear(1.0f);
	g_camera3D->SetFar(10000.0f);


	return true;
}


void GameCamera::Update()
{
	// プレイヤーの位置
	Vector3 playerPos = m_player->m_position;

	// -----------------------------
	// ① プレイヤーが Z > 400 を超えたらイージング開始
	// -----------------------------
	if (!m_isEasing && playerPos.z > 400.0f and m_stageEasingNumber == 0)
	{
		m_isEasing = true;
		m_easeTimer = 0.0f;

		// 現在のカメラ相対位置を開始点として記録
		m_startPos = m_toCameraPos;

		// 目的のカメラ相対位置（あなたが指定した値）
		m_targetPos.Set(1200.0f, 750.0f, 0.0f);
	}

	// -----------------------------
	// ② イージング処理中
	// -----------------------------
	if (m_isEasing)
	{
		m_easeTimer += g_gameTime->GetFrameDeltaTime();

		float t = m_easeTimer / m_easeDuration;
		if (t >= 1.0f)
		{
			m_toCameraPos = m_targetPos;  // 最終値をセット
			m_isEasing = false;
			m_stageEasingNumber = 1;
		}
		else
		{
			float ease = 1.0f - (1.0f - t) * (1.0f - t);
			m_toCameraPos = m_startPos + (m_targetPos - m_startPos) * ease;
		}
	}



	// -----------------------------
	// ① プレイヤーが x < -14800.0f を超えたらイージング開始
	// -----------------------------
	if (!m_isEasing2 && playerPos.x < -14800.0f and m_stageEasingNumber == 1)
	{
		m_isEasing2 = true;
		m_easeTimer = 0.0f;

		// 現在のカメラ相対位置を開始点として記録
		m_startPos = m_toCameraPos;

		// 目的のカメラ相対位置（あなたが指定した値）
		m_targetPos.Set(0.0f, 750.0f, -1200.0f);
	}

	// -----------------------------
	// ② イージング処理中
	// -----------------------------
	if (m_isEasing2)
	{
		m_easeTimer += g_gameTime->GetFrameDeltaTime();

		float t = m_easeTimer / m_easeDuration;
		if (t >= 1.0f)
		{
			m_toCameraPos = m_targetPos;  // 最終値をセット
			m_isEasing2 = false;
			m_stageEasingNumber = 2;
		}
		else
		{
			float ease = 1.0f - (1.0f - t) * (1.0f - t);
			m_toCameraPos = m_startPos + (m_targetPos - m_startPos) * ease;
		}
	}


	//カメラの更新
	//注視点を計算する。
	Vector3 target = m_player->m_position;
	//プレイヤーの足元からちょっと上を注視点とする。
	target.y += 80.0f;

	if (!m_isEasing)
	{
		Vector3 toCameraPosOld = m_toCameraPos;

		float x = g_pad[0]->GetRStickXF();
		float y = g_pad[0]->GetRStickYF();

		Quaternion  qRot;
		qRot.SetRotationDeg(Vector3::AxisY, 1.3f * x);
		qRot.Apply(m_toCameraPos);

		Vector3 axisX;
		axisX.Cross(Vector3::AxisY, m_toCameraPos);
		axisX.Normalize();
		qRot.SetRotationDeg(axisX, 1.3f * y);
		qRot.Apply(m_toCameraPos);
	}

	Vector3 toPosDir = m_toCameraPos;
	toPosDir.Normalize();
	//if (toPosDir.y < -0.2f)
	//{
	//	//あまりにも下を向きすぎたら、回転をなかったことにする。
	//	m_toCameraPos = toCameraPosOld;
	//}
	//else if (toPosDir.y > 0.9f)
	//{
	//	//あまりにも上を向きすぎたら、回転をなかったことにする。
	//	m_toCameraPos = toCameraPosOld;
	//}

	//視点を計算する。
	Vector3 pos = target + m_toCameraPos;
	

	//メインカメラに注視点と視点を設定する。
	g_camera3D->SetTarget(target);
	g_camera3D->SetPosition(pos);

	//カメラの更新
	g_camera3D->Update();
}


void GameCamera::Render(RenderContext& rc)
{

}


float GameCamera::EaseOutCubic(float t)
{
	t -= 1.0f;
	return t * t * t + 1.0f;
}

Vector3 GameCamera::Lerp(const Vector3& a, const Vector3& b, float t)
{
	return a + (b - a) * t;
}

