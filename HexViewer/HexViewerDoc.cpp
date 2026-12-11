
// HexViewerDoc.cpp: CHexViewerDoc 類別的實作
//

#include "pch.h"
#include "framework.h"
// SHARED_HANDLERS 可以定義在實作預覽、縮圖和搜尋篩選條件處理常式的
// ATL 專案中，並允許與該專案共用文件程式碼。
#ifndef SHARED_HANDLERS
#include "HexViewer.h"
#endif

#include "HexViewerDoc.h"

#include <propkey.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CHexViewerDoc

IMPLEMENT_DYNCREATE(CHexViewerDoc, CDocument)

BEGIN_MESSAGE_MAP(CHexViewerDoc, CDocument)
	ON_COMMAND(ID_FILE_OPEN, &CHexViewerDoc::OnFileOpen)
	ON_COMMAND(ID_CHECK_FLUSH, &CHexViewerDoc::OnCheckFlush)
	ON_UPDATE_COMMAND_UI(ID_CHECK_FLUSH, &CHexViewerDoc::OnUpdateCheckFlush)
END_MESSAGE_MAP()


// CHexViewerDoc 建構/解構

CHexViewerDoc::CHexViewerDoc() noexcept
	: m_uLines(0)
	, m_ullFileLength(0)
	, m_pFileData(NULL)
{
	// TODO: 在此加入一次建構程式碼

}

CHexViewerDoc::~CHexViewerDoc()
{
}

BOOL CHexViewerDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// TODO: 在此加入重新初始化程式碼
	// (SDI 文件會重用此文件)

	return TRUE;
}




// CHexViewerDoc 序列化

void CHexViewerDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
		// TODO: 在此加入儲存程式碼
		CFile *pFile = ar.GetFile();
		CString strLineText;
		for (UINT i = 0; i < m_uLines; ++i) {
			GetLineText(i, strLineText);
			strLineText += TEXT("\r\n");
			pFile->Write(strLineText, strLineText.GetLength() * sizeof(TCHAR));
		}
	}
	else
	{
		// TODO: 在此加入載入程式碼
		CFile *pFile = ar.GetFile();
		m_ullFileLength = pFile->GetLength();
		HANDLE hMap = CreateFileMapping(pFile->m_hFile, NULL, PAGE_READONLY, 0, 0, NULL);
		if (!hMap)
			return;
		m_pFileData = (BYTE*)MapViewOfFile(hMap, FILE_MAP_READ, 0, 0, 0);
		if(!m_pFileData){
			CloseHandle(hMap);
			return;
		}
		m_uLines = (UINT)(m_ullFileLength + BYTES_ONE_LINE - 1 ) / BYTES_ONE_LINE;
	}
}

#ifdef SHARED_HANDLERS

// 縮圖的支援
void CHexViewerDoc::OnDrawThumbnail(CDC& dc, LPRECT lprcBounds)
{
	// 修改這段程式碼以繪製文件的資料
	dc.FillSolidRect(lprcBounds, RGB(255, 255, 255));

	CString strText = _T("TODO: implement thumbnail drawing here");
	LOGFONT lf;

	CFont* pDefaultGUIFont = CFont::FromHandle((HFONT) GetStockObject(DEFAULT_GUI_FONT));
	pDefaultGUIFont->GetLogFont(&lf);
	lf.lfHeight = 36;

	CFont fontDraw;
	fontDraw.CreateFontIndirect(&lf);

	CFont* pOldFont = dc.SelectObject(&fontDraw);
	dc.DrawText(strText, lprcBounds, DT_CENTER | DT_WORDBREAK);
	dc.SelectObject(pOldFont);
}

// 搜尋處理常式的支援
void CHexViewerDoc::InitializeSearchContent()
{
	CString strSearchContent;
	// 設定來自文件資料的搜尋內容。
	// 內容部分應該以 ";" 隔開

	// 範例:     strSearchContent = _T("point;rectangle;circle;ole object;");
	SetSearchContent(strSearchContent);
}

void CHexViewerDoc::SetSearchContent(const CString& value)
{
	if (value.IsEmpty())
	{
		RemoveChunk(PKEY_Search_Contents.fmtid, PKEY_Search_Contents.pid);
	}
	else
	{
		CMFCFilterChunkValueImpl *pChunk = nullptr;
		ATLTRY(pChunk = new CMFCFilterChunkValueImpl);
		if (pChunk != nullptr)
		{
			pChunk->SetTextValue(PKEY_Search_Contents, value, CHUNK_TEXT);
			SetChunkValue(pChunk);
		}
	}
}

#endif // SHARED_HANDLERS

// CHexViewerDoc 診斷

#ifdef _DEBUG
void CHexViewerDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CHexViewerDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}
#endif //_DEBUG


// CHexViewerDoc 命令


void CHexViewerDoc::DeleteContents()
{
	// TODO:  在此添加专用代码和/或调用基类
	if (m_pFileData) {
		UnmapViewOfFile(m_pFileData);
		m_pFileData = nullptr;
	}
	m_ullFileLength = 0;
	m_uLines = 0;

		
	CDocument::DeleteContents();
}


// 获取特定行的内容
void CHexViewerDoc::GetLineText(UINT uLine, CString & strText)
{
	if (uLine >= m_uLines)
		return;

	BYTE p[BYTES_ONE_LINE + 1];
	::ZeroMemory(p, BYTES_ONE_LINE + 1);
	UINT uCount = BYTES_ONE_LINE, 
		uIndex = uLine * BYTES_ONE_LINE;

	if ((uIndex + uCount) > m_ullFileLength)
		uCount = (UINT)m_ullFileLength - uIndex;
	::CopyMemory(p, m_pFileData + uIndex, uCount);

	CStringA strTemp;
	strTemp.Format("%0.8X    %0.2X %0.2X %0.2X %0.2X "\
		"%0.2X %0.2X %0.2X %0.2X - %0.2X %0.2X %0.2X %0.2X "\
		"%0.2X %0.2X %0.2X %0.2X    ", uLine * 16, p[0], p[1],
		p[2], p[3], p[4], p[5], p[6], p[7], p[8], p[9], p[10],
		p[11], p[12], p[13], p[14], p[15]);

	for (UINT i = 0; i < uCount; ++i) {
		if (!IsCharAlphaNumericA(p[i]))
			p[i] = '.';
	}

	strTemp += CString(p);
	//如果该行要显示的字符不足，则将相应位置的字符改为空格
	if (uCount < 16) {
		UINT pos1 = 59;
		UINT pos2 = 60;
		UINT j = 16 - uCount;

		for (UINT i = 0; i<j; i++) {
			strTemp.SetAt(pos1, ' ');
			strTemp.SetAt(pos2, ' ');
			pos1 -= 3;
			pos2 -= 3;
			if (pos1 == 35) {
				strTemp.SetAt(35, ' ');
				strTemp.SetAt(36, ' ');
				pos1 = 33;
				pos2 = 34;
			}
		}
	}

	int nBytes = ::MultiByteToWideChar(CP_ACP, 0, (LPCCH)strTemp, -1, nullptr, 0);
	LPTSTR pBuff;
	try {
		pBuff = new TCHAR[nBytes];
	}
	catch (CMemoryException *e) {
		e->Delete();
		return;
	}
	::MultiByteToWideChar(CP_ACP, 0, strTemp, -1, pBuff, nBytes * sizeof(TCHAR));

	strText = pBuff;
	delete[] pBuff;
}



void CHexViewerDoc::OnFileOpen()
{
	CFileDialog dlg(TRUE);
	if (dlg.DoModal() != IDOK)
		return;

	DeleteContents();
	ClearPathName();
	SetModifiedFlag(FALSE);
	OnDocumentEvent(CDocument::onAfterCloseDocument);

	AfxGetApp()->OpenDocumentFile(dlg.GetPathName());
}


void CHexViewerDoc::OnCheckFlush()
{
	if(m_strPathName.IsEmpty())
		return;
	CString strPathName(m_strPathName);

	DeleteContents();
	ClearPathName();
	SetModifiedFlag(FALSE);
	OnDocumentEvent(CDocument::onAfterCloseDocument);

	AfxGetApp()->OpenDocumentFile(strPathName);
}


void CHexViewerDoc::OnUpdateCheckFlush(CCmdUI *pCmdUI)
{
	pCmdUI->Enable(!m_strPathName.IsEmpty());
}
