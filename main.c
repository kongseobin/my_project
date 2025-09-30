#define _CRT_SECURE_NO_WARNINGS // sprintf_s 사용 경고 해제
#include <windows.h>            // Windows API 사용
#include <stdio.h>              // 입출력
#include <stdlib.h>             // 문자열을 숫자로 변환
#include <string.h>             // 문자열 함수
#include <stdbool.h>            // bool
#include <math.h>               // 수학 함수

// 컨트롤 ID
// 1000~1999번대의 수로 지정
// 왜 그렇게 하는가? => 보편적으로 해당 숫자 범위에 있는 수로 버튼과 텍스트 박스
#define IDC_DISPLAY         1000
#define IDC_BTN_0           1001
#define IDC_BTN_1           1002
#define IDC_BTN_2           1003
#define IDC_BTN_3           1004
#define IDC_BTN_4           1005
#define IDC_BTN_5           1006
#define IDC_BTN_6           1007
#define IDC_BTN_7           1008
#define IDC_BTN_8           1009
#define IDC_BTN_9           1010
#define IDC_BTN_DOT         1011
#define IDC_BTN_C           1012
#define IDC_BTN_ADD         1013
#define IDC_BTN_SUB         1014
#define IDC_BTN_MUL         1015
#define IDC_BTN_DIV         1016
#define IDC_BTN_EQ          1017
#define IDC_RADIO_GENERAL   2000
#define IDC_RADIO_VOLUME    2001

// 버튼 레이아웃
#define BTN_W       50  // 버튼 너비
#define BTN_H       40  // 버튼 높이
#define SP          10  // 버튼 간격
#define START_X     20  // 왼쪽 가로 여백 (시작 좌표)
#define DISP_Y      30  // 디스플레이 Y좌표
#define DISP_H      40  // 디스플레이 높이
#define ROW1_Y      (DISP_Y + DISP_H + SP)  // 버튼 첫번째 줄 Y좌표
#define ROW2_Y      (ROW1_Y + BTN_H + SP)   // 버튼 두번째 줄 Y좌표
#define ROW3_Y      (ROW2_Y + BTN_H + SP)   // 버튼 세번째 줄 Y좌표
#define ROW4_Y      (ROW3_Y + BTN_H + SP)   // 버튼 네번째 줄 Y좌표
#define ROW5_Y      (ROW4_Y + BTN_H + SP)   // 버튼 다섯번째 줄 Y좌표

// 입력 자릿수 제한
// 실제 컴퓨터에서 사용하는 기본 계산기를 참고하여 '16자리'로 제한함
#define MAX_INPUT_LEN 16

// 결과값이 너무 클 경우 과학적 표기법 (e 표기) 사용
static const double e_mark = 1e16;

// 파이 값
static const double PI = 3.14159265358979323846;

// 전역 변수
static HWND hDisplay, hLyLabel, hRadioGeneral, hRadioVolume;
static char displayText[100] = "0"; // 문자열 버퍼
static double currentResult = 0.0;  // 계산 결과 저장
static char currentOp = 0;          // 현재 연산자
static bool newInput = true;        // 새 입력 여부
static bool hasDecimal = false;     // 소수점 입력 여부

// 모드 설정
// 0 - 일반 계산기, 1 - 우주 부피 계산기
static int mode = 0;

// 사칙연산 함수
// Switch 문 사용
static double calculate(double a, double b, char op) {
    switch (op) {
    case '+': return a + b;
    case '-': return a - b;
    case '*': return a * b;
    case '/': return (b != 0.0) ? (a / b) : 0.0;
    }
    return b;
}

// 결과 포맷 지정 함수 
static void formatResult(double value, char* buf, size_t bufSize) {

    // 절댓값 계산
    double absVal = fabs(value);

    // 과학적 표기법 사용 조건
    // printf를 쓰니까 계속 실행 오류가 떠서 sprintf_s 사용
    // 조건에 따라 value에 있는 실수 값을 소수점 3자리 수까지의 지수 표기법 (e) 으로 변환하여 문자열 배열 buf에 저장한다.
    // 버퍼의 최대 크기는 bufSize 만큼이다.
    if (absVal >= e_mark) {
        sprintf_s(buf, bufSize, "%.3e", value);
    }
    else if (fabs(value - round(value)) < 1e-10) {
        sprintf_s(buf, bufSize, "%.0f", value);
    }
    // 소수점 3번쨰 자리까지 표시
    else {
        sprintf_s(buf, bufSize, "%.3f", value);

        // 불필요한 소수점 아래 0 제거
        for (int i = strlen(buf) - 1; i > 0; --i) {
            if(buf[i] == '0') {
               buf[i] = '\0'; // 0을 제거
            }
            else if (buf[i] == '.') {
                buf[i] = '\0'; // 소수점도 제거
                break; // 소수점이 제거되면 반복 종료
            }
            else {
                break; // 숫자가 나오면 반복 종료
			}
		}
    }
}


// 메세지 처리 함수
// 버튼을 눌렀을 때의 실행 작용
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {

    // 창을 생성할 때
    case WM_CREATE:

        // 계산기 모드 라디오 버튼
        hRadioGeneral = CreateWindowA("BUTTON", "일반 계산", WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON | WS_GROUP, START_X, 5, 100, 20, hwnd, (HMENU)IDC_RADIO_GENERAL, NULL, NULL);
        hRadioVolume = CreateWindowA("BUTTON", "우주 부피", WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON, START_X + 100 + SP, 5, 100, 20, hwnd, (HMENU)IDC_RADIO_VOLUME, NULL, NULL);
        // 라디오 버튼의 기본 선택을 설정 (일반 계산)
        SendMessageA(hRadioGeneral, BM_SETCHECK, BST_CHECKED, 0);

        //결과창 생성
        hDisplay = CreateWindowA("EDIT", displayText, WS_CHILD | WS_VISIBLE | WS_BORDER | ES_RIGHT | ES_READONLY, START_X, DISP_Y, BTN_W * 4 + SP * 3, DISP_H, hwnd, (HMENU)IDC_DISPLAY, NULL, NULL);

        // 숫자와 연산자 버튼 생성
        // CreateWindowA (클래스 이름, 표시될 텍스트, 스타일, X좌표 (왼쪽 기준), Y좌표 (위쪽 기준), 너비, 높이, 부모 윈도우 핸들, 컨트롤 ID, 인스턴스 핸들, 추가 매개변수)
        CreateWindowA("BUTTON", "C", WS_CHILD | WS_VISIBLE, START_X, ROW1_Y, BTN_W, BTN_H, hwnd, (HMENU)IDC_BTN_C, NULL, NULL);
        CreateWindowA("BUTTON", "÷", WS_CHILD | WS_VISIBLE, START_X + (BTN_W + SP) * 3, ROW1_Y, BTN_W, BTN_H, hwnd, (HMENU)IDC_BTN_DIV, NULL, NULL);
        CreateWindowA("BUTTON", "7", WS_CHILD | WS_VISIBLE, START_X, ROW2_Y, BTN_W, BTN_H, hwnd, (HMENU)IDC_BTN_7, NULL, NULL);
        CreateWindowA("BUTTON", "8", WS_CHILD | WS_VISIBLE, START_X + (BTN_W + SP), ROW2_Y, BTN_W, BTN_H, hwnd, (HMENU)IDC_BTN_8, NULL, NULL);
        CreateWindowA("BUTTON", "9", WS_CHILD | WS_VISIBLE, START_X + (BTN_W + SP) * 2, ROW2_Y, BTN_W, BTN_H, hwnd, (HMENU)IDC_BTN_9, NULL, NULL);
        CreateWindowA("BUTTON", "×", WS_CHILD | WS_VISIBLE, START_X + (BTN_W + SP) * 3, ROW2_Y, BTN_W, BTN_H, hwnd, (HMENU)IDC_BTN_MUL, NULL, NULL);
        CreateWindowA("BUTTON", "4", WS_CHILD | WS_VISIBLE, START_X, ROW3_Y, BTN_W, BTN_H, hwnd, (HMENU)IDC_BTN_4, NULL, NULL);
        CreateWindowA("BUTTON", "5", WS_CHILD | WS_VISIBLE, START_X + (BTN_W + SP), ROW3_Y, BTN_W, BTN_H, hwnd, (HMENU)IDC_BTN_5, NULL, NULL);
        CreateWindowA("BUTTON", "6", WS_CHILD | WS_VISIBLE, START_X + (BTN_W + SP) * 2, ROW3_Y, BTN_W, BTN_H, hwnd, (HMENU)IDC_BTN_6, NULL, NULL);
        CreateWindowA("BUTTON", "-", WS_CHILD | WS_VISIBLE, START_X + (BTN_W + SP) * 3, ROW3_Y, BTN_W, BTN_H, hwnd, (HMENU)IDC_BTN_SUB, NULL, NULL);
        CreateWindowA("BUTTON", "1", WS_CHILD | WS_VISIBLE, START_X, ROW4_Y, BTN_W, BTN_H, hwnd, (HMENU)IDC_BTN_1, NULL, NULL);
        CreateWindowA("BUTTON", "2", WS_CHILD | WS_VISIBLE, START_X + (BTN_W + SP), ROW4_Y, BTN_W, BTN_H, hwnd, (HMENU)IDC_BTN_2, NULL, NULL);
        CreateWindowA("BUTTON", "3", WS_CHILD | WS_VISIBLE, START_X + (BTN_W + SP) * 2, ROW4_Y, BTN_W, BTN_H, hwnd, (HMENU)IDC_BTN_3, NULL, NULL);
        CreateWindowA("BUTTON", "+", WS_CHILD | WS_VISIBLE, START_X + (BTN_W + SP) * 3, ROW4_Y, BTN_W, BTN_H, hwnd, (HMENU)IDC_BTN_ADD, NULL, NULL);
        CreateWindowA("BUTTON", "0", WS_CHILD | WS_VISIBLE, START_X, ROW5_Y, BTN_W * 2 + SP, BTN_H, hwnd, (HMENU)IDC_BTN_0, NULL, NULL);
        CreateWindowA("BUTTON", ".", WS_CHILD | WS_VISIBLE, START_X + (BTN_W + SP) * 2, ROW5_Y, BTN_W, BTN_H, hwnd, (HMENU)IDC_BTN_DOT, NULL, NULL);
        CreateWindowA("BUTTON", "=", WS_CHILD | WS_VISIBLE, START_X + (BTN_W + SP) * 3, ROW5_Y, BTN_W, BTN_H, hwnd, (HMENU)IDC_BTN_EQ, NULL, NULL);

        // 사용법 안내 텍스트
        CreateWindowA(
            "STATIC",
            "<계산기 사용법>\r\n\n 1) 모드 선택\r\n - 상단에 있는 라디오 버튼 중 1택\r\n\n 2) 일반 계산\r\n - 숫자와 연산자를 입력한 뒤에,\r\n '=' 버튼을 클릭\r\n\n 3)우주 부피 계산\r\n - 구하려는 부피의 반지름을 입력\r\n - 반지름의 길이 단위는 '광년'\r\n - 반지름 입력 후, '=' 클릭\r\n\n 4) 기타사항\r\n - 16자리 수까지 입력 가능 \r\n - 소수점 결과값은 3번째 자리까지",
            WS_CHILD | WS_VISIBLE,
            START_X + (BTN_W * 4 + SP * 3 + 20), DISP_Y, 250, 290, hwnd, NULL, NULL, NULL);
        break;

    //버튼 클릭 실행
    case WM_COMMAND: {
        int id = LOWORD(wParam);

        // 라디오 버튼 "일반 계산"이 클릭 되었을 때
        if (id == IDC_RADIO_GENERAL) {
            mode = 0;
            
            // 계산 상태 초기화
            strcpy(displayText, "0");
            currentResult = 0;
            currentOp = 0;
            newInput = true;
            hasDecimal = false;
            SetWindowTextA(hDisplay, displayText);

        }

        // 라디오 버튼 "우주 부피"이 클릭 되었을 때
        else if (id == IDC_RADIO_VOLUME) {
            mode = 1;
            
            // 계산 상태 초기화
            strcpy(displayText, "0");
            currentResult = 0;
            currentOp = 0;
            newInput = true;
            hasDecimal = false;
            SetWindowTextA(hDisplay, displayText);

        }

        // 0~9 버튼을 눌렀을 때
        else if (id >= IDC_BTN_0 && id <= IDC_BTN_9) {

            // 새로운 입력 : 문자열 & 소수점 사용 여부 초기화 (빈 문자열, 사용 안 함) 후 입력 상태를 진행중으로 변경
            if (newInput) { strcpy(displayText, ""); newInput = false; hasDecimal = false; }
            // 입력된 문자열 길이 측정 후 len에 저장
            size_t len = strlen(displayText);
            // 입력한 문자열의 길이가 16자리를 초과하지 않았는지 검사
            // 16자리를 초과하지 않았을 경우에만 숫자 초과
            if (len < MAX_INPUT_LEN) {
                // 클릭한 버튼에 대응하는 숫자를 문자열 맨 끝에 추가
                // id는 현재 누른 버튼의 ID
                displayText[len] = '0' + (id - IDC_BTN_0);
                // 문자열 종료 기호를 넣기 위해 문자열 길이에 1을 추가
                displayText[len + 1] = '\0';
                // 입력창에 문자열을 표시
                SetWindowTextA(hDisplay, displayText);
            }
        }

        // 소수점 버튼을 눌렀을 때
        else if (id == IDC_BTN_DOT) {
            //문자열의 길이 측정 후 len에 저장
            size_t len = strlen(displayText);
            // 소수점이 없는 경우 AND 문자열의 최대 길이 16을 넘지 않았을 경우에만 소수점 추가 허용
            if (!hasDecimal && len < MAX_INPUT_LEN) {
                // 새 입력일 경우 "0"으로 시작
                // 그 후 새 입력 설정을 해제하고 다음으로 클릭하는 숫자를 이어붙이게함
                if (newInput) { strcpy(displayText, "0"); newInput = false; }
                // 소수점을 입력했을 경우 문자열 맨 끝에 "."을 붙임
                strcat(displayText, ".");
                // 소수점이 추가 되었음을 선언
                hasDecimal = true;
                // 입력창에 문자열을 표시
                SetWindowTextA(hDisplay, displayText);
            }
        }

        // 초기화 버튼을 눌렀을 때
        else if (id == IDC_BTN_C) {
            // 문자열 초기화
            strcpy(displayText, "0");
            // 계산 결과 초기화
            currentResult = 0;
            // 선택한 연산자 초기화
            currentOp = 0;
            // 새로운 입력 설정
            newInput = true;
            // 소수점 여부 초기화
            hasDecimal = false;
            // 표시창에 "0" 표시
            SetWindowTextA(hDisplay, displayText);
        }

        // 연산자 버튼을 눌렀을 때
        else if (id == IDC_BTN_ADD || id == IDC_BTN_SUB || id == IDC_BTN_MUL || id == IDC_BTN_DIV) {
            // "우주 부피"를 계산하는 모드일 경우 연산자를 무시
            if (mode == 1) {}
            // "일반 계산" 모드일 경우
            else {
                // 문자열에 있는 텍스트를 '실수형 숫자'로 변환하여 val에 저장
                double val = atof(displayText);
                // 이전에 연산이 있었을 경우 (누적 계산을 할 경우)
                if (currentOp) {
                    // 지금까지 입력한 숫자와 연산자를 계산
                    currentResult = calculate(currentResult, val, currentOp);
                    // 계산한 값 (currentResult)을 문자열로 변환하고 저장
                    formatResult(currentResult, displayText, sizeof(displayText));
                    // 표시창 (hDisplay)에 문자열 출력
                    SetWindowTextA(hDisplay, displayText);
                }
                // 이전에 연산이 없었을 경우 (누적 계산이 없는 경우)
                else currentResult = val;
                // 현재 연산자 기억
                currentOp = (id == IDC_BTN_ADD ? '+' :
                    id == IDC_BTN_SUB ? '-' :
                    id == IDC_BTN_MUL ? '*' :
                    '/');
                // 다음 계산은 새로 시작
                newInput = true;
                hasDecimal = false;
            }
        }

        // 우주 부피 계산 모드에서 결과값을 도출할 때
        else if (id == IDC_BTN_EQ) {
            // 우주 부피 모드 일때
            if (mode == 1) {
                // 입력된 값을 r에 저장
                double r = atof(displayText);
                // 우주의 부피를 구하는 공식 (구의 부피를 구하는 공식)
                double vol = (4.0 / 3.0) * PI * r * r * r;
                // 계산 결과를 문자열로 변환 후 buf에 저장
                char buf[100];
                formatResult(vol, buf, sizeof(buf));
                // 계산 결과 뒤에 단위 (광년^3)을 붙임
                strcat(buf, " 광년^3");
                // 완성된 문자열을 표시창에 출력
                SetWindowTextA(hDisplay, buf);
                // 다음 계산은 새로 시작
                newInput = true;
                hasDecimal = false;
            }

            // '=' 버튼을 눌렀을 때 (계산 결과를 실행할 때)
            // 계산식 여부 확인
            else if (currentOp) {
                // 계산식이 존재할 경우, 입력한 텍스트를 숫자로 변환
                double val = atof(displayText);
                // 계산 실행
                currentResult = calculate(currentResult, val, currentOp);
                // 계산값을 문자열로 변환
                formatResult(currentResult, displayText, sizeof(displayText));
                // 표시창에 결과값 출력
                SetWindowTextA(hDisplay, displayText);
                // 연산자 초기화
                currentOp = 0;
                // 다음 계산은 새로 시작
                newInput = true;
                hasDecimal = false;
            }
        }
        break;
    }

                   // Windows API 종료
    case WM_DESTROY:
        PostQuitMessage(0); // 종료 요청
        break;
    default:
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
    return 0;
}

// 진입점
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    WNDCLASSA wc = { 0 };
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "WinCalc";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    if (!RegisterClassA(&wc))return 0;

    //창 크기 계산
    int calcAreaW = START_X * 2 + BTN_W * 4 + SP * 3;
    int infoAreaW = 220;
    int clientW = calcAreaW + infoAreaW + 50;
    int clientH = DISP_Y + DISP_H + SP + (BTN_H + SP) * 5 + SP;

    // 외곽선 포함 크기로 변환
    RECT wr = { 0, 0, clientW, clientH };
    AdjustWindowRect(&wr, WS_OVERLAPPEDWINDOW & ~(WS_THICKFRAME | WS_MAXIMIZEBOX), FALSE);
    int winW = wr.right - wr.left, winH = wr.bottom - wr.top;

    // 윈도우 창 생성
    // CreateWindowA (등록 클래스 이름, 윈도우 제목, 윈도우 스타일, X위치, Y위치, 너비, 높이, 부모 윈도우 핸들, 메뉴 핸들 or 컨트롤 ID, 인스턴스 핸들, 추가 정보)
    HWND hwnd = CreateWindowA("WinCalc", "계산기", WS_OVERLAPPEDWINDOW & ~(WS_THICKFRAME | WS_MAXIMIZEBOX), CW_USEDEFAULT, CW_USEDEFAULT, winW, winH, NULL, NULL, hInstance, NULL);
    if (!hwnd)return 0;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    // 메세지 루프 (사용자 입력 감지 및 처리)
    // 누가 무엇을 누르고, 무엇을 하려했는지를 살피며 요청에 맞게 실행하는 것을 자동으로 처리
    MSG msg;
    // 운영체제로부터 메세지를 받아옴
    while (GetMessageA(&msg, NULL, 0, 0)) {
        // 키보드 메세지를 번역하여 문자 메세지로 변환
        TranslateMessage(&msg);
        // 메세지를 '윈도우 프로시저'에 전달
        DispatchMessageA(&msg);
    }

    // 프로세스 종료 코드 반환
    return (int)msg.wParam;
}