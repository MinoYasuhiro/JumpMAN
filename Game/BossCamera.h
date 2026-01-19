#pragma once
class Player;
class BossCamera :public IGameObject
{
	public:
	BossCamera();
	~BossCamera();
	bool Start() override;
	void Update() override;
	Vector3 m_toCameraPos; //注視点から視点までのベクトル
	Player* m_player = nullptr;
};

