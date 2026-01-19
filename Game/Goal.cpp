#include "stdafx.h"
#include "Goal.h"
#include "Player.h"
#include "GameClear.h"
#include "BackGround2.h"
#include "Game.h"
#include "NextStage.h"


Goal::Goal()
{
}

Goal::~Goal()
{
}

bool Goal::Start()
{
    m_modelRender.Init("Assets/modelData/Goal.tkm");

    m_player = FindGO<Player>("player");
    m_backGround2 = FindGO<BackGround2>("backGround2");
    m_game = FindGO<Game>("game");

    m_rotation.SetRotationDegY(180.0f); m_modelRender.SetRotation(m_rotation);
    m_modelRender.SetPosition(m_position);
    m_modelRender.Update();

    //当たり判定を生成する。 
     m_collisionObject = NewGO<CollisionObject>(0, "collsionObject"); m_collisionObject->CreateMesh( //メッシュ=オブジェクトの形に当たり判定を作る。 
         Vector3::Zero, //障害物の座標。 
         Quaternion::Identity, //障害物の回転。 
         m_modelRender.GetModel(), //ゲーム内のオブジェクト 
         m_modelRender.GetModel().GetWorldMatrix() ); m_collisionObject->SetIsEnableAutoDelete(false); //collisitionの設定で作成したメッシュが自動的に消えるようになっているためそれをfalseにした

    // ★ 重要：この処理は禁止（自分自身を取得してしまうため）
    // m_goal = FindGO<Goal>("goal");

    return true;
}

void Goal::Update()
{
    // ★ nullチェック（安全）
    if (!m_player || !m_collisionObject || !m_game) {
        return;
    }

    // ★ Game 側から削除指示が来た場合
    if (isGoalEnd) {
        return;    // ここでは絶対に DeleteGO(this) をしない
    }

    // ★ プレイヤーとゴールの当たり判定
    if (m_collisionObject->IsHit(m_player->m_characterController))
    {
        // 次のステージに行く
        m_nextStage = NewGO<NextStage>(0, "nextStage");

        m_game->m_isEnd = true;

        DeleteGO(m_backGround2);
        m_backGround2 = nullptr;

        // ★ 自分を消さない！Game がやる
        isGoalEnd = true;
    }

    m_modelRender.Update();
}
void Goal::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}



