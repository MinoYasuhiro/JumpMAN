#include "stdafx.h"
#include "Floor.h"
#include "Player.h"
#include "BackGround.h"
#include "GameCamera.h"
#include "BackGround2.h"
#include "Goal.h"

bool Floor::Start()
{
	m_modelRender.Init("Assets/modelData/Stage.ue.yuka.tkm");
	

	m_rot.SetRotationDegY(180.0f);
	m_modelRender.SetRotation(m_rot);

	m_modelRender.Update();
	
	m_physicsStaticObject.CreateFromModel(m_modelRender.GetModel(), m_modelRender.GetModel().GetWorldMatrix());

	m_stageDeleteTimer = 0.0f;

	m_player = FindGO<Player>("player");
	m_backGround = FindGO<BackGround>("backGround");
	m_gameCamera = FindGO<GameCamera>("gameCamera");
	m_backGround2 = FindGO<BackGround2>("backGround2");
	m_goal = FindGO<Goal>("goal");

	return true;
}


void Floor::Update()
{
	Vector3 floorPos = Vector3{ -15300,1600,3200 };

	Vector3 diff = m_player->GetPosition() - floorPos;

	//プレイヤーにある程度近かったら
	if (diff.Length() <= 300.0f and m_stageNumber == 0)
	{
		if (m_player->killEnemyCount >= 11)
		{
			m_stageNumber = 1;


			m_backGround2 = NewGO<BackGround2>(0, "backGround2");
			m_goal = NewGO<Goal>(0, "goal");

			m_player->m_dropDeadHeight = -8000; //落下死する高さを変更

			m_player->m_rot.SetRotationDegY(45.0f);
			m_player->m_modelRender.SetRotation(m_player->m_rot);

			m_player->Teleport(Vector3{ -15300, -6800, 3200 });
			m_gameCamera->m_toCameraPos.Set(1200.0f, 750.0f, 0.0f);

			EnemyCreate = 1;

			DeleteGO(m_backGround);
		}
		
		else
		{
			m_player->Teleport(Vector3{ -15300.0f, 2000.0f, 2500.0f });
		}
	}

	////デバック用簡易テレポート処理
	//if (g_pad[0]->IsTrigger(enButtonB) and m_stageNumber == 0)
	//{
	//	m_stageNumber = 1;


	//	m_backGround2 = NewGO<BackGround2>(0, "backGround2");
	//	m_goal = NewGO<Goal>(0, "goal");

	//	m_player->m_dropDeadHeight = -8000; //落下死する高さを変更

	//	m_player->m_rot.SetRotationDegY(45.0f);
	//	m_player->m_modelRender.SetRotation(m_player->m_rot);

	//	m_player->Teleport(Vector3{ -15300, -6800, 3200 });
	//	m_gameCamera->m_toCameraPos.Set(1200.0f, 750.0f, 0.0f);

	//	EnemyCreate = 1;
	//	


	//	DeleteGO(m_backGround);
	//	
	//}

	m_modelRender.Update();

}


void Floor::Render(RenderContext&rc)
{
	m_modelRender.Draw(rc);
}
