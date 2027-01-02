// ヘッダのインクルード
// 独自のヘッダ
#include "MainWindow.h"	// CMainWindow
#include "resource.h"	// IDM_MAINMENU, ID_FILE_EXIT, ID_FILE_OPEN
#include "FileDialog.h"	// CFileDialog

// ウィンドウクラス登録関数RegisterClass.
BOOL CMainWindow::RegisterClass(HINSTANCE hInstance) {

	// CWindow::RegisterClassでクラス名"Aoi32"を登録.
	return CWindow::RegisterClass(hInstance, _T("Aoi32"));	// 登録の結果をそのまま返す.

}

// コンストラクタCMainWindow.
CMainWindow::CMainWindow() : CWindow() {

	// メンバの初期化.
	m_pMainMenu = NULL;	// m_pMainMenuをNULLで初期化.
	m_pEdit = NULL;	// m_pEditをNULLで初期化.
	m_pTextFile = NULL;	// m_pTextFileをNULLで初期化.

}

// デストラクタ~CMainWindow.
CMainWindow::~CMainWindow() {

	// メニューの後始末.
	if (m_pMainMenu != NULL) {	// m_pMainMenuがNULLでない時.
		delete m_pMainMenu;	// deleteでm_pMainMenuを破棄.
		m_pMainMenu = NULL;	// m_pMainMenuにNULLをセット.
	}

	// エディットコントロールの後始末.
	if (m_pEdit != NULL) {	// m_pEditがNULLでない時.
		delete m_pEdit;	// deleteでm_pEditを破棄.
		m_pEdit = NULL;	// m_pEditにNULLをセット.
	}

	// テキストファイルの後始末.
	if (m_pTextFile != NULL) {	// m_pTextFileがNULLでない時.
		delete m_pTextFile;	// deleteでm_pTextFileを破棄.
		m_pTextFile = NULL;	// m_pTextFileにNULLをセット.
	}

}

// ウィンドウの作成が開始された時.
int CMainWindow::OnCreate(HWND hwnd, LPCREATESTRUCT lpCreateStruct) {

	// 基底クラスのOnCreateを呼ぶ.
	int nRet = CWindow::OnCreate(hwnd, lpCreateStruct);	// CWindow::OnCreateの戻り値をnRetに格納.

	// メニューリソースを読み込んで, ウィンドウにセットする.
	m_pMainMenu = new CMenu();	// CMenuオブジェクトを作成し, m_pMainMenuに格納.
	if (m_pMainMenu->LoadMenu(lpCreateStruct->hInstance, IDM_MAINMENU)) {	// IDM_MAINMENUをロードできた場合.
		SetMenu(m_pMainMenu);	// SetMenuでm_pMainMenuをセット.
	}

	// テキストを表示するエディットコントロールを作成する（大きさはOnSizeで合わせる）.
	m_pEdit = new CEditCore();	// CEditCoreオブジェクトを作成し, m_pEditに格納.
	m_pEdit->Create(_T(""), WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_BORDER, 0, 0, 0, 0, hwnd, NULL, lpCreateStruct->hInstance);	// 子ウィンドウとして作成.

	// 開いたテキストを保持するオブジェクトを作成する.
	m_pTextFile = new CTextFile();	// CTextFileオブジェクトを作成し, m_pTextFileに格納.
	// 文字コードは推測しない(BOM→UTF-8→Shift_JIS→EUC-JPの自前判定を使う).
	m_pTextFile->m_bDetectEnc = FALSE;	// 推測オフ.

	// 基底クラスの戻り値を返す.
	return nRet;	// returnでnRetを返す.

}

// ウィンドウのサイズが変更された時.
void CMainWindow::OnSize(UINT nType, int cx, int cy) {

	// 基底クラスのOnSizeを呼ぶ.
	CWindow::OnSize(nType, cx, cy);	// CWindow::OnSizeを呼ぶ.

	// エディットコントロールをクライアント領域いっぱいに広げる.
	if (m_pEdit != NULL) {	// m_pEditがNULLでない時.
		m_pEdit->MoveWindow(0, 0, cx, cy);	// MoveWindowでクライアント領域全体に合わせる.
	}

}

// コマンドが発生した時.
BOOL CMainWindow::OnCommand(WPARAM wParam, LPARAM lParam) {

	// 「ファイル」→「開く」なら, ファイルを開く.
	if (LOWORD(wParam) == ID_FILE_OPEN) {	// メニューID(LOWORD)がID_FILE_OPENの時.
		OnFileOpen();	// OnFileOpenでファイルを開く.
		return TRUE;	// 処理をしたのでTRUE.
	}

	// 「ファイル」→「終了」なら, ウィンドウを破棄する.
	if (LOWORD(wParam) == ID_FILE_EXIT) {	// メニューID(LOWORD)がID_FILE_EXITの時.
		Destroy();	// Destroyでウィンドウを破棄. WM_DESTROY→OnDestroy→PostQuitMessageで終了する.
		return TRUE;	// 処理をしたのでTRUE.
	}

	// それ以外は基底クラスに任せる.
	return CWindow::OnCommand(wParam, lParam);	// CWindow::OnCommandの戻り値をそのまま返す.

}

// 「ファイル→開く」: ファイルを開いてエディットコントロールに表示.
BOOL CMainWindow::OnFileOpen() {

	// "開く"ダイアログを表示する.
	CFileDialog dlg(TRUE, NULL, NULL, OFN_HIDEREADONLY | OFN_FILEMUSTEXIST, _T("テキストファイル(*.txt)|*.txt|すべてのファイル(*.*)|*.*||"), this);	// 開くダイアログCFileDialogを作成.
	if (dlg.DoModal() != IDOK) {	// キャンセルなら何もしない.
		return FALSE;	// 開かなかったのでFALSE.
	}

	// ファイルを読み込み, 文字コードを判定してテキストとして持つ.
	BOOL bRet = m_pTextFile->Read(dlg.GetOFN().lpstrFile);	// 選んだファイルをReadで読み込み.
	if (!bRet) {	// 読み込みに失敗した時.
		::MessageBox(NULL, _T("ファイルを開けませんでした。"), _T("Aoi32"), MB_OK | MB_ICONERROR);	// エラーを表示.
		return FALSE;	// 失敗したのでFALSE.
	}

	// テキストをエディットコントロールに表示する.
	m_pEdit->SetWindowText(m_pTextFile->m_tstrText.c_str());	// SetWindowTextで表示.
	return TRUE;	// 成功したのでTRUE.

}
