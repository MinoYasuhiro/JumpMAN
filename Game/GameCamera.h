#pragma once
class Player;
class GameCamera:public IGameObject
{
public:
	GameCamera();
	~GameCamera();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;

	Vector3 m_toCameraPos; //注視点から視点までのベクトル
	Player* m_player = nullptr;


	bool m_isEasing = false;       // イージング中か？
	bool m_isEasing2 = false;       // イージング中か？
	float m_easeTimer = 0.0f;      // イージング経過時間
	float m_easeDuration = 2.0f;   // 2秒で移動（調整可）

	Vector3 m_startPos;            // 開始位置
	Vector3 m_targetPos;           // 目的位置
	int m_stageEasingNumber = 0;      //ステージイージング番号

	float EaseOutCubic(float t);
	Vector3 Lerp(const Vector3& a, const Vector3& b, float t);
};

