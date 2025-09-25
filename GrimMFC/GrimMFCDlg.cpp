
// GrimMFCDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "GrimMFC.h"
#include "GrimMFCDlg.h"
#include "afxdialogex.h"

#include <random>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
public:
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CGrimMFCDlg 대화 상자



CGrimMFCDlg::CGrimMFCDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_GRIMMFC_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CGrimMFCDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CGrimMFCDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_LBUTTONDOWN()
	ON_BN_CLICKED(IDC_BTN_CLEAR_ALL, &CGrimMFCDlg::OnBnClickedBtnClearAll)
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_EN_CHANGE(IDC_EDIT_CLICK_CIRCLE, &CGrimMFCDlg::ClickCircleEdit)
	ON_EN_CHANGE(IDC_EDIT_BIG_CIRCLE, &CGrimMFCDlg::BigCircleEdit)
	ON_BN_CLICKED(IDC_BTN_RANDOM, &CGrimMFCDlg::OnBnClickedBtnRandom)
	ON_BN_CLICKED(IDC_BTN_REPEAT, &CGrimMFCDlg::OnBnClickedBtnRepeat)
END_MESSAGE_MAP()


// CGrimMFCDlg 메시지 처리기

BOOL CGrimMFCDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.

	GetDlgItem(IDC_STATIC_CLICK_CIRCLE)->MoveWindow(660, 20, 100, 20);
	GetDlgItem(IDC_EDIT_CLICK_CIRCLE)->MoveWindow(660, 40, 100, 30);
	GetDlgItem(IDC_STATIC_BIG_CIRCLE)->MoveWindow(660, 90, 100, 20);
	GetDlgItem(IDC_EDIT_BIG_CIRCLE)->MoveWindow(660, 110, 100, 30);

	GetDlgItem(IDC_BTN_CLEAR_ALL)->MoveWindow(660, 170, 100, 30);

	GetDlgItem(IDC_BTN_RANDOM)->MoveWindow(660, 230, 100, 30);
	GetDlgItem(IDC_BTN_REPEAT)->MoveWindow(660, 270, 100, 30);



	// 스레드 시작
	wtThreads = AfxBeginThread(thrProc, this);

	m_cpCircleCenter[0] = CPoint(-1, -1);
	m_cpCircleCenter[1] = CPoint(-1, -1);
	m_cpCircleCenter[2] = CPoint(-1, -1);

	int nWidth = 640; // 가로폭 픽셀
	int nHeight = 480; // 세로폭 픽셀
	int nBpp = 8; // gray level

	m_rcDraw = CRect(0, 0, nWidth, nHeight);

	// 이미지 생성
	m_image.Create(nWidth, -nHeight, nBpp); 

	if (nBpp == 8) {
		static RGBQUAD rgb[256];
		for (int i = 0; i < 256; i++)
			rgb[i].rgbRed = rgb[i].rgbGreen = rgb[i].rgbBlue = i;
		m_image.SetColorTable(0, 256, rgb);
	}

	int nPitch = m_image.GetPitch();
	unsigned char* fm = (unsigned char*)m_image.GetBits();
	for (int y = 0; y < nHeight; ++y)
		memset(fm + y * nPitch, 0xFF, nWidth);

	m_nClickCount = 0; 

	CClientDC dc(this);
	m_image.Draw(dc, 0, 0);

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CGrimMFCDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CGrimMFCDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CGrimMFCDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}





void CGrimMFCDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	CPoint ptCircle;

	// 클릭한 부분이 그림 창 내부일 때
	if (point.x > m_rcDraw.left && point.x < m_rcDraw.right &&
		point.y > m_rcDraw.top && point.y < m_rcDraw.bottom) {

		// 3개의 클릭 원 그릴 때
		if (m_nClickCount <= 2) {
			m_cpCircleCenter[m_nClickCount] = point;
			m_nClickCount++;

			UpdateDisplay();

		}
		// 클릭원을 다 그린후 이동할때 (혹은 무의미 클릭)
		else {

			m_nCircleCurrent = -1;

			for (int i = 0; i <= 2; i++)
			{
				ptCircle = m_cpCircleCenter[i];

				// 마우스가 클릭원 내부를 클릭하면
				if (CheckDistance(ptCircle, point, m_nClickCircleR)) {
					m_nCircleCurrent = i;
				}
			}
		}
	}
	else {
		m_nCircleCurrent = -1;
	}

	CDialogEx::OnLButtonDown(nFlags, point);
}

void CGrimMFCDlg::OnLButtonUp(UINT nFlags, CPoint point)
{

	m_nCircleCurrent = 0;

	CDialogEx::OnLButtonUp(nFlags, point);
}


void CGrimMFCDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// 클릭한 부분이 그림 창 내부일 때
	if (point.x > m_rcDraw.left && point.x < m_rcDraw.right &&
		point.y > m_rcDraw.top && point.y < m_rcDraw.bottom) {

		if (nFlags == MK_LBUTTON && m_nCircleCurrent != -1)
		{
			m_cpCircleCenter[m_nCircleCurrent] = point;
		}
		UpdateDisplay();
	}

	CDialogEx::OnMouseMove(nFlags, point);
}


// nDistance 보다 거리가 이하이면 True
BOOL CGrimMFCDlg::CheckDistance(CPoint pt1, CPoint pt2, int nDistance) {

	int nX = pt1.x - pt2.x;
	int nY = pt1.y - pt2.y;

	if (nX * nX + nY * nY <= nDistance * nDistance) {
		return true;
	}
	else {
		return false;
	}
}



void CGrimMFCDlg::OnBnClickedBtnClearAll()
{

	m_cpCircleCenter[0] = CPoint(-1, -1);
	m_cpCircleCenter[1] = CPoint(-1, -1);
	m_cpCircleCenter[2] = CPoint(-1, -1);

	m_nClickCount = 0;
	m_nCircleCurrent = -1;

	int nWidth = m_image.GetWidth(); // 가로폭 픽셀
	int nHeight = m_image.GetHeight(); // 세로폭 픽셀

	int nPitch = m_image.GetPitch();
	unsigned char* fm = (unsigned char*)m_image.GetBits();
	for (int y = 0; y < nHeight; ++y)
		memset(fm + y * nPitch, 0xFF, nWidth);

	UpdateDisplay();
}


void CGrimMFCDlg::DrawClickCircle(int centerX, int centerY) {
	int nGray = 100;
	int nWidth = m_image.GetWidth(); // 가로폭 픽셀
	int nHeight = m_image.GetHeight(); // 세로폭 픽셀
	unsigned char* fm = (unsigned char*)m_image.GetBits(); // 내가 만든 이미지의 첫번째 포인터의 값을 가져오겠다.
	int nPitch = m_image.GetPitch();


	// 원의 반지름을 설정한다.
	int r = m_nClickCircleR;

	for (int j = centerY - r; j < centerY + r; j++) {
		for (int i = centerX - r; i < centerX + r; i++) {
			int dx = i - centerX;
			int dy = j - centerY;
			if (vaildImgPos(i, j) && (dx * dx + dy * dy <= r * r)) {
				fm[j * nPitch + i] = nGray;
			}
		}
	}
}

void CGrimMFCDlg::UpdateDisplay() {

	int nWidth = 640; // 가로폭 픽셀
	int nHeight = 480; // 세로폭 픽셀
	int nBpp = 8; // gray level

	int nPitch = m_image.GetPitch();
	unsigned char* fm = (unsigned char*)m_image.GetBits();
	for (int y = 0; y < nHeight; ++y)
		memset(fm + y * nPitch, 0xFF, nWidth);

	if (m_nClickCount == 3) {
		DrawBigCircle();
	}

	for (int i = 0; i <= 2; i++) {
		if (m_cpCircleCenter[i].x != -1 && m_cpCircleCenter[i].y != -1) {
			DrawClickCircle(m_cpCircleCenter[i].x, m_cpCircleCenter[i].y);
		}
	}

	CClientDC dc(this);
	m_image.Draw(dc, 0, 0);
}

BOOL CGrimMFCDlg::vaildImgPos(int x, int y)
{
	int nWidth = m_image.GetWidth();
	int nHeight = m_image.GetHeight();

	CRect rect(0, 0, nWidth, nHeight);

	return rect.PtInRect(CPoint(x, y)); // Cpoint값으로 바꿔 준다.

}


void CGrimMFCDlg::ClickCircleEdit()
{
	int n = 0;
	n = GetDlgItemInt(IDC_EDIT_CLICK_CIRCLE);

	m_nClickCircleR = n;

	UpdateDisplay();
}


void CGrimMFCDlg::BigCircleEdit()
{
	int n = 0;
	n = GetDlgItemInt(IDC_EDIT_BIG_CIRCLE);

	m_nBigCircleR = n;

	UpdateDisplay();
}


void CGrimMFCDlg::OnBnClickedBtnRandom()
{
	m_nClickCount = 3;

	for (int i = 0; i <= 2; i++) {
		CPoint cp = CPoint(GetRandomNumber(0, 640), GetRandomNumber(0, 480));
		m_cpCircleCenter[i] = cp;
	}

	UpdateDisplay();
}

int CGrimMFCDlg::GetRandomNumber(int minVal, int maxVal)
{
	static std::random_device rd;
	static std::mt19937 gen(rd());
	std::uniform_int_distribution<> dist(minVal, maxVal);
	return dist(gen);
}

UINT CGrimMFCDlg::thrProc(LPVOID pParam)
{
	CGrimMFCDlg* pOwner = (CGrimMFCDlg*)pParam;

	int nCount = 0;

	while(true){
		if (pOwner->m_bThreadStart) {
			pOwner->m_bThreadRunning = true;

			if (nCount < 10) {	// 10회 반복
				Sleep(500);
				pOwner->OnBnClickedBtnRandom();

				nCount++;
			}
			else {
				nCount = 0;

				pOwner->m_bThreadRunning = false;
				pOwner->m_bThreadStart = false;
			}
		}
	}

	return 0;
}

void CGrimMFCDlg::OnBnClickedBtnRepeat()
{
	if (m_bThreadRunning == false) {
		m_bThreadStart = true;
	}
}

void CGrimMFCDlg::DrawBigCircle()
{
	// 3개 클릭 점 중앙 좌표
	CPoint p1 = m_cpCircleCenter[0];
	CPoint p2 = m_cpCircleCenter[1];
	CPoint p3 = m_cpCircleCenter[2];

	// 중심/반지름 계산
	double x1 = (double)p1.x, y1 = (double)p1.y;
	double x2 = (double)p2.x, y2 = (double)p2.y;
	double x3 = (double)p3.x, y3 = (double)p3.y;

	double D = 2.0 * (x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2));
	if (fabs(D) < 1e-9) {
		// 일직선에 가까우면 패스
		return;
	}

	double x1s = x1 * x1 + y1 * y1;
	double x2s = x2 * x2 + y2 * y2;
	double x3s = x3 * x3 + y3 * y3;

	double ux = (x1s * (y2 - y3) + x2s * (y3 - y1) + x3s * (y1 - y2)) / D;
	double uy = (x1s * (x3 - x2) + x2s * (x1 - x3) + x3s * (x2 - x1)) / D;

	double dxR = x1 - ux;
	double dyR = y1 - uy;
	int R = (int)std::lround(std::sqrt(dxR * dxR + dyR * dyR));
	if (R <= 0) {
		// 엄청 작으면 패스
		return;
	}

	int W = m_nBigCircleR;   // 큰 원 두께

	// 이미지 접근
	int nWidth = m_image.GetWidth();
	int nHeight = m_image.GetHeight();
	unsigned char* fm = (unsigned char*)m_image.GetBits();
	int nPitch = m_image.GetPitch();
	if (!fm || nWidth <= 0 || nHeight <= 0) return;

	// 큰 원 그리기
	int cx = (int)std::lround(ux);
	int cy = (int)std::lround(uy);
	int outer = R + W;
	int inner = (R > W) ? (R - W) : 0;

	int outer2 = outer * outer;
	int inner2 = inner * inner;

	unsigned char nBlack = 0;

	for (int j = cy - outer; j <= cy + outer; ++j) {

		// 화면 밖 행이면 스킵
		if (j < 0 || j >= nHeight) 
			continue;

		unsigned char* row = fm + j * nPitch;

		for (int i = cx - outer; i <= cx + outer; ++i) {
			if (!vaildImgPos(i, j)) 
				continue;  // 화면 밖 픽셀은 스킵

			int dx = i - cx;
			int dy = j - cy;
			int d2 = dx * dx + dy * dy;

			if (d2 <= outer2 && d2 >= inner2) {
				row[i] = nBlack;
			}
		}
	}
}