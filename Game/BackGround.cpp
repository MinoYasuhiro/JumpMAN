#include "stdafx.h"
#include "BackGround.h"
#include "Player.h"

BackGround::BackGround()
{
}

BackGround::~BackGround()
{
}

bool BackGround::Start()
{
    m_modelRender.Init("Assets/modelData/Stage.ue1.tkm"); // 上ステージ
   
    m_rotation.SetRotationDegY(180.0f);
    m_modelRender.SetRotation(m_rotation);

    m_modelRender.Update();

    m_physicsStaticObject.CreateFromModel(
        m_modelRender.GetModel(),
        m_modelRender.GetModel().GetWorldMatrix());
       
    m_player = FindGO<Player>("player");

    return true;
}

void BackGround::Update()
{
         m_modelRender.Update();
 }

void BackGround::Render(RenderContext& rc)
{
        m_modelRender.Draw(rc);
}