#include "stdafx.h"
#include "Player.h"
#include "FireBall.h"
#include"sound/SoundEngine.h"
#include"sound/SoundSource.h"

Player::Player()
{

}


Player::~Player()
{

}


bool Player::Start()
{
	//アニメーションクリップをロードする。
	m_animationClips[enAnimationClip_Idle].Load("Assets/animData/idle.tka");
	m_animationClips[enAnimationClip_Idle].SetLoopFlag(true);
	m_animationClips[enAnimationClip_Walk].Load("Assets/animData/walk.tka");
	m_animationClips[enAnimationClip_Walk].SetLoopFlag(true);
	m_animationClips[enAnimationClip_Jump].Load("Assets/animData/jump.tka");
	m_animationClips[enAnimationClip_Jump].SetLoopFlag(false);
	m_animationClips[enAnimationClip_Run].Load("Assets/animData/run.tka");
	m_animationClips[enAnimationClip_Run].SetLoopFlag(true);


	//モデルの初期化
	m_modelRender.Init("Assets/modelData/unityChan.tkm",m_animationClips,enAnimationClip_Num,enModelUpAxisY);

	//初期位置の設定
	m_position = Vector3(0.0f, 100.0f, -200.0f);
	m_modelRender.SetPosition(m_position);
	m_isPlayRunSound = true;


	//キャラクターコントローラーの初期化
	m_characterController.Init(25.0f, 50.0f, m_position);

	if (!m_fireBall)m_fireBall = FindGO<FireBall>("fireball");

	m_dropDeadHeight = -100; //落下死する高さを設定

	//走る音を読み込む
	g_soundEngine->ResistWaveFileBank(4, "Assets/sound/dasshu.wav");
	//ジャンプの音を読み込む。
	g_soundEngine->ResistWaveFileBank(5, "Assets/sound/Jump1.wav");

	g_soundEngine->ResistWaveFileBank(9, "Assets/sound/terepo-to.wav");

	return true;
}


void Player::Update()
{
	//移動処理
	Move();

	//回転処理
	Rotate();

	//ステート管理。
	ManageState();

	//アニメーションの再生。
	PlayAnimation();

	//射撃処理
	Shoot();

	DamageTimer();	//ダメージタイマー処理

	drop();//落下処理

	PlayRunSound(); //走る音再生
	


	//モデルの更新。
	m_modelRender.Update();
}


void Player::Move()
{
	//xzの移動速度を0.0fにする。
	m_moveSpeed.x = 0.0f;
	m_moveSpeed.z = 0.0f;

	//左スティックの入力量を取得。
	Vector3 stickL;
	stickL.x = g_pad[0]->GetLStickXF();
	stickL.y = g_pad[0]->GetLStickYF();

	//カメラの前方向と右方向のベクトルを持ってくる。
	Vector3 forward = g_camera3D->GetForward();
	Vector3 right = g_camera3D->GetRight();

	//y軸方向には移動させない。
	forward.y = 0.0f;
	right.y = 0.0f;

	float speed = 1.0f;

	//走る。 padのセレクトまたは、キーボードのスペース気が押されたら。
	if (g_pad[0]->IsPress(enButtonSelect))
	{
		//移動速度が３倍になる。
		speed = 3.0f;
	}


	////左スティックの入力量に500.0fを乗算。
	right *= stickL.x * 500.0f * speed;
	forward *= stickL.y * 500.0f * speed;
	 
	//デバック用
	//左スティックの入力量に5000.0fを乗算。
	/*right *= stickL.x * 5000.0f * speed;
	forward *= stickL.y * 5000.0f * speed;*/

	//移動速度にスティックの入力量を加算する。
	m_moveSpeed += right + forward;

	//地面についていたら。
	if (m_characterController.IsOnGround())
	{
		//重力をなくす。
		m_moveSpeed.y = 0.0f;


		//Aボタンが押されたら。
		if (g_pad[0]->IsTrigger(enButtonA))
		{
			//ジャンプする。
			//もとは1600.0f
			m_moveSpeed.y = 1600.0f;
			//デバック用
			/*m_moveSpeed.y = 3000.0f;*/
			//ジャンプの音を再生する。
			SoundSource* se = NewGO<SoundSource>(0);
			se->Init(5);
			//se->SetVolume(0.8f);
			se->Play(false);
		}

	}
	//地面についてなかったら。
	else
	{
		//重力を発生させる。
		m_moveSpeed.y -= 100.0f;
	}
	
	//キャラクターコントローラーを使って座標を移動させる。
	m_position = m_characterController.Execute(m_moveSpeed, 1.0f / 60.0f);

	//絵描きさんに座標を教える。
	m_modelRender.SetPosition(m_position);

}


void Player::Rotate()
{
	//xかzの移動側があったら（スティックの入力があったら.)
	if (fabsf(m_moveSpeed.x) >= 0.001f || fabsf(m_moveSpeed.z) >= 0.001f)
	{
		//キャラクターの方向を変える。
		m_rotation.SetRotationYFromDirectionXZ(m_moveSpeed);
		//絵描きさんに回転を教える。
		m_modelRender.SetRotation(m_rotation);
	}
}


void Player::ManageState()
{	//地面についていなかったら。
	if (m_characterController.IsOnGround() == false)
	{
		//ステートを１にする　（１＝ジャンプ中）
		m_playerState = 1;
	}
	//地面についていて、xかzの移動速度があったら（スティックの入力があったら。）
	else if (fabsf(m_moveSpeed.x) >= 0.001f || fabsf(m_moveSpeed.z) >= 0.001f)
	{
		if (g_pad[0]->IsPress(enButtonSelect) == true)
		{
			//ステートを３にする。（３＝走っている）
			m_playerState = 3;
		}
		else
		{
			//ステートを２にする。（２＝歩いている）
			m_playerState = 2;
		}
	}
	else	//xとzの移動速度がなかったら。
	{
		//ステートを０にする。（０＝待機）
		m_playerState = 0;
	}
}


void Player::PlayAnimation()
	{
		//ステートによってアニメーションを変える。
		switch (m_playerState)
		{
			//ステートが０だったら
		case 0: //待機アニメーションを再生する。
			m_modelRender.PlayAnimation(enAnimationClip_Idle);
			break;
			//ステートが１だったら
		case 1://ジャンプアニメーションを再生する。
			m_modelRender.PlayAnimation(enAnimationClip_Jump);
			break;
			//ステートが２だったら
		case 2://歩くアニメーションを再生する。	
			m_modelRender.PlayAnimation(enAnimationClip_Walk);
			break;
			//ステートが３だったら
		case 3://走るアニメーションを再生する。
			m_modelRender.PlayAnimation(enAnimationClip_Run);
			break;
		}
	}


void Player::Shoot()
{
	if (m_itemCount > 0)
	{
		if (g_pad[0]->IsTrigger(enButtonY))
		{
			m_fireBall = NewGO<FireBall>(0, "fireball");

			// 位置をプレイヤー位置に
			m_fireBall->m_position = m_position;
			m_fireBall->m_position.y += 50.0f;

			// ★ プレイヤーの向きを渡す
			m_fireBall->m_rotation = m_rotation;

			m_itemCount--;
		}
	}
}

	/*if (m_fireBall != nullptr)
	{
		if (m_fireBall->m_isShoot)
		{
			DeleteGO(m_fireBall);
			m_fireBall = nullptr;
		}
	}*/



void Player::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);

	////アイテム数表示用フォントレンダラーの描画処理
	////プレイヤーの座標を表示する。
	////表示する座標を設定する。
	//m_itemCountFont.SetPosition({ -600.0f,100.0f,0.0f });
	////表示する色を設定する。
	//m_itemCountFont.SetColor(g_vec4White);
	////プレイヤーの座標を取得
	//Vector3 pos = GetPosition();
	//座標を文字列に変換
	//wchar_t buf[128];
	//swprintf(buf, 128, L"アイテムカウント%d", m_itemCount);
	////テキストをセット
	//m_itemCountFont.SetText(buf);
	////フォントを描画
	//m_itemCountFont.Draw(rc);
}


void Player::DamageTimer()
{
	//無敵状態の場合
	if (m_isInvincible)
	{
		//無敵時間をカウント
		m_invincibleTimer += g_gameTime->GetFrameDeltaTime();
		//無敵時間が2秒を超えたら
		if (m_invincibleTimer > 2.0f)
		{
			//無敵状態を解除
			m_isInvincible = false;
			m_invincibleTimer = 0.0f;
		}
	}
}

void Player::Teleport(const Vector3& newPos)
{
	// 1. キャラコンの本体を移動させる（物理に反映）
	m_characterController.SetPosition(newPos);

	// 2. レンダリングの方にも即反映
	m_modelRender.SetPosition(newPos);

	SoundSource* se = NewGO<SoundSource>(0);
	se->Init(9);
	//se->SetVolume(3.5f);
	se->Play(false);

	m_modelRender.Update();      // Start の後は1回呼べばOK
}

	void Player::drop()
	{
		float dt = g_gameTime->GetFrameDeltaTime();

		bool onGround = m_characterController.IsOnGround();

		// 地面に降りた瞬間を検出
		if (onGround && !m_wasOnGround)
		{
			// 着地した瞬間に安全位置を即保存
			m_lastSafePosition = GetPosition();
			m_savePlayerPositionTimer = 0.0f;
		}

		// 継続して地面にいる場合は時間間隔で保存
		if (onGround)
		{
			m_savePlayerPositionTimer += dt;
			if (m_savePlayerPositionTimer >= 0.3f)
			{
				m_lastSafePosition = GetPosition();
				m_savePlayerPositionTimer = 0.0f;
			}
		}

		// 落下判定（例）
		if (m_position.y < m_dropDeadHeight)
		{
			m_lastSafePosition.y += 10.0f; // 少しだけ上に戻す
			Teleport(m_lastSafePosition);
			m_PlayerHP--;
		}

		m_wasOnGround = onGround;
	}

	void Player::PlayRunSound()
	{
		if(m_isPlayRunSound == true)
		{
			return; //走る音再生中じゃなかったら、何もしない。
		}
		//プレイヤーステートが２（走り）だったら。
		if (m_playerState == 3)
		{
			//走る音が再生されていなかったら。
			if (m_runSound == nullptr)
			{
				//走る音を再生する。
				m_runSound = NewGO<SoundSource>(0);
				m_runSound->Init(4);
				m_runSound->SetVolume(1.0f);
				m_runSound->Play(true);
			}
		}
		else
		{
			//走る音が再生されていたら。
			if (m_runSound != nullptr)
			{
				DeleteGO(m_runSound); //走る音を削除する。
				m_runSound = nullptr; //ポインタをnullptrにする。
			}
		}
	}

	
	

