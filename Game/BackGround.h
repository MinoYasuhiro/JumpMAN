#pragma once
class Player;
class BackGround:public IGameObject
{
public:
	BackGround();
	~BackGround();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;

	ModelRender m_modelRender;	//ステージ上
	
	ModelRender m_modelRender4; //ステージ下。

	PhysicsStaticObject m_physicsStaticObject;
	PhysicsStaticObject m_physicsStaticObject4;

	bool m_prevStageState = false;
	
	

	Quaternion m_rotation;
	ModelRender m_modelRender1;	//透明床
	ModelRender m_modelRender2;
	bool stageMakeState = false;
	Player* m_player = nullptr;
};

