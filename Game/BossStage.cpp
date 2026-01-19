#include "stdafx.h"
#include "BossStage.h"

BossStage::BossStage()
{
}

BossStage::~BossStage()
{
}

bool BossStage::Start()
{
    m_modelRender.Init("Assets/modelData/ground.tkm"); // 下ステージ

    m_rotation.SetRotationDegY(180.0f);
    m_modelRender.SetRotation(m_rotation);

    m_modelRender.Update();

    m_physicsStaticObject.CreateFromModel(
        m_modelRender.GetModel(),
        m_modelRender.GetModel().GetWorldMatrix());

	return true;
}

void BossStage::Update()
{
	m_modelRender.Update();
}

void BossStage::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}
