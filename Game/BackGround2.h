#pragma once
class BackGround2 :public IGameObject
{
public:
	BackGround2();
	~BackGround2();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;
	ModelRender m_modelRender;	//ステージ上
	PhysicsStaticObject m_physicsStaticObject;
	Quaternion m_rotation;
	ModelRender m_modelRender1;	//透明床
	ModelRender m_modelRender2;
	bool stageMakeState = false;
};

