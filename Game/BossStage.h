#pragma once
class BossStage : public IGameObject
{
	public:
	BossStage();
	~BossStage();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;
	ModelRender m_modelRender;	//ステージ上
	PhysicsStaticObject m_physicsStaticObject;
	Quaternion m_rotation;
};

