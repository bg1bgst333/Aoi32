// 二重インクルード防止
#ifndef __MAIN_WINDOW_H__
#define __MAIN_WINDOW_H__

// ヘッダのインクルード
// 独自のヘッダ
#include "Window.h"	// CWindow
#include "Menu.h"	// CMenu
#include "EditCore.h"	// CEditCore
#include "TextFile.h"	// CTextFile

// メインウィンドウクラスCMainWindow
class CMainWindow : public CWindow {

	// publicメンバ
	public:

		// メンバ変数
		CMenu* m_pMainMenu;	// CMenuオブジェクトポインタm_pMainMenu.
		CEditCore* m_pEdit;	// テキストを表示するエディットコントロールm_pEdit.
		CTextFile* m_pTextFile;	// 開いたテキストファイルm_pTextFile.

		// staticメンバ関数
		static BOOL RegisterClass(HINSTANCE hInstance);	// ウィンドウクラス登録関数RegisterClass.
		static UINT EncodeToMenuId(CTextFile::ENCODING enc);	// 文字コードからメニューIDを取得.
		static CTextFile::ENCODING MenuIdToEncode(UINT nID);	// メニューIDから文字コードを取得.

		// publicメンバ関数
		// コンストラクタ・デストラクタ
		CMainWindow();	// コンストラクタCMainWindow()
		virtual ~CMainWindow();	// デストラクタ~CMainWindow()

		// メンバ関数
		virtual int OnCreate(HWND hwnd, LPCREATESTRUCT lpCreateStruct);	// ウィンドウの作成が開始された時.
		virtual void OnSize(UINT nType, int cx, int cy);	// ウィンドウのサイズが変更された時.
		virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);	// コマンドが発生した時.
		BOOL OnFileOpen();	// 「ファイル→開く」: ファイルを開いてエディットコントロールに表示.
		void OnEncode(UINT nID);	// 「文字コード」メニュー: 文字コードを設定し, ラジオチェックを付ける.
		void CheckEncodeMenu(UINT nID);	// 文字コードのラジオチェックを付ける.

};

#endif
