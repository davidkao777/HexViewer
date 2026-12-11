
// HexViewerDoc.h: CHexViewerDoc 類別的介面
//


#pragma once


class CHexViewerDoc : public CDocument
{
protected: // 僅從序列化建立
	CHexViewerDoc() noexcept;
	DECLARE_DYNCREATE(CHexViewerDoc)

// 屬性
public:

// 作業
public:

// 覆寫
public:
	virtual BOOL OnNewDocument();
	virtual void Serialize(CArchive& ar);
#ifdef SHARED_HANDLERS
	virtual void InitializeSearchContent();
	virtual void OnDrawThumbnail(CDC& dc, LPRECT lprcBounds);
#endif // SHARED_HANDLERS

// 程式碼實作
public:
	virtual ~CHexViewerDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:

// 產生的訊息對應函式
protected:
	DECLARE_MESSAGE_MAP()

#ifdef SHARED_HANDLERS
	// 為搜尋處理常式設定搜尋內容的 Helper 函式
	void SetSearchContent(const CString& value);
#endif // SHARED_HANDLERS
public:
	// 文档的总行数
	UINT m_uLines;
	// 当前文件的大小
	ULONGLONG m_ullFileLength;
	// 文件内容
	BYTE* m_pFileData;
	virtual void DeleteContents();
	// 获取特定行的内容
	void GetLineText(UINT uLine, CString & strText);
	void CloseFile();
	afx_msg void OnFileOpen();
	afx_msg void OnCheckFlush();
	afx_msg void OnUpdateCheckFlush(CCmdUI *pCmdUI);
};
