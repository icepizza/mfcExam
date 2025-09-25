
// GrimMFCDlg.h: 헤더 파일
//

#pragma once


// CGrimMFCDlg 대화 상자
class CGrimMFCDlg : public CDialogEx
{
// 생성입니다.
public:
	CGrimMFCDlg(CWnd* pParent = nullptr);	// 표준 생성자입니다.

private:
	CImage m_image;

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_GRIMMFC_DIALOG };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 지원입니다.


// 구현입니다.
protected:
	HICON m_hIcon;

	// 생성된 메시지 맵 함수
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedBtnClearAll();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);


	int m_nClickCount = 0;
	CRect	m_rcDraw;

	CPoint m_cpCircleCenter[3];
	void DrawClickCircle(int x, int y);
	VOID UpdateDisplay();
	BOOL vaildImgPos(int x, int y);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

	int m_nCircleCurrent = -1;

	BOOL CheckDistance(CPoint pt1, CPoint pt2, int nDistance);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void ClickCircleEdit();

	int m_nClickCircleR = 0;
	int m_nBigCircleR = 0;
	afx_msg void BigCircleEdit();
	afx_msg void OnBnClickedBtnRandom();

	int GetRandomNumber(int minVal, int maxVal);

	BOOL m_bThreadStart = false;
	BOOL m_bThreadRunning = false;
	CWinThread* wtThreads;
	static UINT thrProc(LPVOID pParam);
	afx_msg void OnBnClickedBtnRepeat();

	void DrawBigCircle();
	void DrawThickLineSegment(CPoint A, CPoint B, int thickness, unsigned char nBlack);
};
