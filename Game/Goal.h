#pragma once
class BackGround2;
class GameClear;
class Player;
class Game;
class NextStage;
class Goal :public IGameObject
{
	public:
	Goal();
	~Goal();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;
	ModelRender m_modelRender;
	PhysicsStaticObject m_physicsStaticObject;
	Player* m_player = nullptr;
	Vector3 m_goalPos;
	GameClear* m_gameClear = nullptr;
	BackGround2* m_backGround2 = nullptr;
	Quaternion m_rotation;
	Vector3 m_position;
	CollisionObject* m_collisionObject = nullptr;
	Game* m_game = nullptr;
	bool isGoalEnd = false;
	Goal* m_goal = nullptr;
	NextStage* m_nextStage = nullptr;
};

