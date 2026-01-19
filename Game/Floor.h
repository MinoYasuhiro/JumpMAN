#pragma once
class BackGround;
class Player;
class GameCamera;
class BackGround2;
class Goal;
class Floor : public IGameObject
{
public:
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc);

	PhysicsStaticObject m_physicsStaticObject;
	ModelRender m_modelRender;
	Quaternion m_rot;
	Vector3 m_position;
	Player* m_player;
	BackGround* m_backGround;
	GameCamera* m_gameCamera;
	BackGround2* m_backGround2;
	float m_stageDeleteTimer = 0.0f;
	bool m_stagePendingDelete = false;
	int m_stageNumber=0;	//ステージ番号
	Goal* m_goal = nullptr;
	int EnemyCreate = 0;



};

