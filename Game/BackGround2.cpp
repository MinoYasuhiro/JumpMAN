#include "stdafx.h"
#include "BackGround2.h"

BackGround2::BackGround2()
{
}

BackGround2::~BackGround2()
{
}

bool BackGround2::Start()
{
    m_modelRender.Init("Assets/modelData/Stage.tkm"); // 下ステージ

    m_rotation.SetRotationDegY(180.0f);
    m_modelRender.SetRotation(m_rotation);   

    m_modelRender.Update();

    m_physicsStaticObject.CreateFromModel(
        m_modelRender.GetModel(),
        m_modelRender.GetModel().GetWorldMatrix());



 

	return true;
}

void BackGround2::Update()
{
	m_modelRender.Update();
}

void BackGround2::Render(RenderContext& rc)
{
	 m_modelRender.Draw(rc);
}
