#include "stdafx.h"
#include "system/system.h"

#include<InitGUID.h>
#include<dxgidebug.h>

#include"Title.h"
#include "Game.h"
#include "BossGame.h"
#include "GameOver.h"




void ReportLiveObjects()
{
	IDXGIDebug* pDxgiDebug;

	typedef HRESULT(__stdcall* fPtr)(const IID&, void**);
	HMODULE hDll = GetModuleHandleW(L"dxgidebug.dll");
	fPtr DXGIGetDebugInterface = (fPtr)GetProcAddress(hDll, "DXGIGetDebugInterface");

	DXGIGetDebugInterface(__uuidof(IDXGIDebug), (void**)&pDxgiDebug);

	// 出力。
	pDxgiDebug->ReportLiveObjects(DXGI_DEBUG_D3D12, DXGI_DEBUG_RLO_DETAIL);
}

///////////////////////////////////////////////////////////////////
// ウィンドウプログラムのメイン関数。
///////////////////////////////////////////////////////////////////
int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nCmdShow)
{
	//ゲームの初期化。
	InitGame(hInstance, hPrevInstance, lpCmdLine, nCmdShow, TEXT("Game"));
	//////////////////////////////////////
	// ここから初期化を行うコードを記述する。
	//////////////////////////////////////

	//Gameクラスのオブジェクトを作成。
	NewGO<Title>(0, "title");
	
	
	//// ★ Game が終了したか監視
	//Game* game = FindGO<Game>("game");
	//bool isGameOverCreated = false;

	//if (!isGameOverCreated && game && game->m_isEnd)
	//{
	//	DeleteGO(game);
	//	game = nullptr;

	//	
	//	isGameOverCreated = true;
	//}


	////BossGameが終了したか監視
	//BossGame* bossGame = FindGO<BossGame>("bossGame");
	//bool isBossGameOverCreated = false;

	//if (!isBossGameOverCreated && bossGame && bossGame->m_isEnd)
	//{
	//	DeleteGO(bossGame);
	//	bossGame = nullptr;

	//	isBossGameOverCreated = true;
	//}

	static bool isGameDeleted = false;
	static bool isBossGameDeleted = false;



	//////////////////////////////////////
	// 初期化を行うコードを書くのはここまで！！！
	//////////////////////////////////////
	
	// ここからゲームループ。
	while (DispatchWindowMessage())
	{
		// Game 終了監視
		if (!isGameDeleted)
		{
			Game* game = FindGO<Game>("game");
			if (game && game->m_isEnd)
			{
				DeleteGO(game);
				isGameDeleted = true;
			}
		}

		// BossGame 終了監視
		if (!isBossGameDeleted)
		{
			BossGame* bossGame = FindGO<BossGame>("bossGame");
			if (bossGame && bossGame->m_isEnd)
			{
				DeleteGO(bossGame);
				isBossGameDeleted = true;
			}
		}
		if (g_pad[0]->IsTrigger(enButtonA) ){
			g_pad[0]->SetVibration(/*durationSec=*/0.5f, /*normalizedPower=*/1.0f);
		}
		K2Engine::GetInstance()->Execute();
	}

	K2Engine::DeleteInstance();

#ifdef _DEBUG
	ReportLiveObjects();
#endif // _DEBUG
	return 0;
}

