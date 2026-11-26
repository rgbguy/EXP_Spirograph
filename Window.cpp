// win32 headers
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// OpenGL related headers
#include <gl/GL.h>
#include <gl/GLU.h>

#define _USE_MATH_DEFINES
#include <math.h>

// STL
#include <vector>
#include <algorithm>

//================================IMGUI==============================================
#include "Window.h"
#include "imgui.h"
#include "imgui_impl_opengl2.h"
#include "imgui_impl_win32.h"
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
//====================================================================================

void IMGUI_initialize();
void IMGUI_display();
void IMGUI_uninitialize();
void clearTrail();
BOOL loadGLTexture(GLuint *texture, TCHAR imageResourceID[]);
void printGLInfo(void);

// OpenGl related libraries
#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")

// Macros
#define WIN_WIDTH 800
#define WIN_HEIGHT 600
#define MAX_SEGMENTS 10

// Global function declarations
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

// Global variable declarations

// Active window related variables
BOOL gbActiveWindow = FALSE;

// Exit key press related
BOOL gbEscapeKeyIsPressed = FALSE;

// Variables related to full screen
BOOL gbFullScreen = FALSE;
HWND ghwnd = NULL;
DWORD dwStyle;
WINDOWPLACEMENT wpPrev;

// Variables related to file I/O
char gszLogFileName[] = "Log.txt";
FILE *gpFile = NULL;

// OpenGl related global variables
HDC ghdc = NULL;
HGLRC ghrc = NULL;

GLuint texture_smiley = 0;

// Spirograph helper type
typedef struct
{
    float x;
    float y;
    float z;
} vec3;

typedef struct Segment
{
    float freq;
    float radius;
} Segment;

int numSegments = 2;
Segment segments[MAX_SEGMENTS];

// Trail storage (endpoints)
static std::vector<vec3> endpointTrail;
static int maxTrailPoints = 50000;
static int trailSampleInterval = 1;
static int trailSampleCounter = 0;
bool followEndpoint = false;
static float speedMultiplier = 1.0f;
bool uiVisible = true;

// ImGui state
static bool g_ImGuiInitialized = false;
static ImVec4 clear_color = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);

// Time
static float t = 0.0f;

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    // Function declaration
    int initialize(void);
    void display(void);
    void update(void);
    void unintialize(void);

    // Variable declarations
    WNDCLASSEX wndclass;
    HWND hwnd;
    MSG msg;
    TCHAR szAppName[] = TEXT("RTR6");
    BOOL bDone = FALSE;

    // Create log file
    gpFile = fopen(gszLogFileName, "w");
    if (gpFile == NULL)
    {
        MessageBox(NULL, TEXT("Log file creation failed!"), TEXT("Error!"), MB_OK);
        exit(0);
    }
    fprintf(gpFile, "Program started successfully \n");

    // Window class initialization
    wndclass.cbSize = sizeof(WNDCLASSEX);
    wndclass.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC; // Keep DC
    wndclass.cbClsExtra = 0;
    wndclass.cbWndExtra = 0;
    wndclass.lpfnWndProc = WndProc;
    wndclass.hInstance = hInstance;
    wndclass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wndclass.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));
    wndclass.hCursor = LoadCursor(NULL, IDC_ARROW);
    wndclass.lpszClassName = szAppName;
    wndclass.lpszMenuName = NULL;
    wndclass.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(MYICON));

    RegisterClassEx(&wndclass);

    // Find screen center coordinates
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);

    // Create Window
    hwnd = CreateWindowEx(WS_EX_APPWINDOW,
                          szAppName,
                          TEXT("rgbguy's Spirograph Maker"),
                          WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_VISIBLE,
                          screenWidth / 2 - WIN_WIDTH / 2,
                          screenHeight / 2 - WIN_HEIGHT / 2,
                          WIN_WIDTH,
                          WIN_HEIGHT,
                          NULL,
                          NULL,
                          hInstance,
                          NULL);

    ghwnd = hwnd;

    ShowWindow(hwnd, iCmdShow);
    UpdateWindow(hwnd);

    // Initialize subsystems
    int result = initialize();
    if (result != 0)
    {
        fprintf(gpFile, "initialize() failed \n");
        DestroyWindow(hwnd);
        hwnd = NULL;
        return -1;
    }
    fprintf(gpFile, "initialize() completed successfully \n");

    SetForegroundWindow(hwnd);
    SetFocus(hwnd);

    // Game loop
    while (bDone == FALSE)
    {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
            {
                bDone = TRUE;
            }
            else
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        else
        {
            if (gbActiveWindow == TRUE)
            {
                if (gbEscapeKeyIsPressed == TRUE)
                {
                    bDone = TRUE;
                }

                display();
                update();
            }
        }
    }

    unintialize();
    return ((int)msg.wParam);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
    void toggleFullscreen(void);
    void resize(int, int);
    void unintialize(void);

    if (g_ImGuiInitialized)
    {
        if (ImGui_ImplWin32_WndProcHandler(hwnd, iMsg, wParam, lParam))
            return true;
    }

    switch (iMsg)
    {
    case WM_CREATE:
        ZeroMemory((void *)&wpPrev, sizeof(WINDOWPLACEMENT));
        wpPrev.length = sizeof(WINDOWPLACEMENT);
        break;

    case WM_SETFOCUS:
        gbActiveWindow = TRUE;
        break;

    case WM_KILLFOCUS:
        gbActiveWindow = FALSE;
        break;

    case WM_ERASEBKGND:
        return 0;

    case WM_SIZE:
        resize(LOWORD(lParam), HIWORD(lParam));
        break;

    case WM_KEYDOWN:
        switch (wParam)
        {
        case VK_ESCAPE:
            gbEscapeKeyIsPressed = TRUE;
            break;
        default:
            break;
        }
        break;

    case WM_CHAR:
        switch (wParam)
        {
        case 'F':
        case 'f':
            if (gbFullScreen == FALSE)
            {
                toggleFullscreen();
                gbFullScreen = TRUE;
            }
            else
            {
                toggleFullscreen();
                gbFullScreen = FALSE;
            }
            break;
        case 'c':
        case 'C':
            clearTrail();
            break;
        case 'U':
        case 'u':
            uiVisible = !uiVisible;
            break;
        case 'x':
            followEndpoint = !followEndpoint;
            break;
        default:
            break;
        }
        break;

    case WM_CLOSE:
        unintialize();
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;

    default:
        break;
    }

    return DefWindowProc(hwnd, iMsg, wParam, lParam);
}

void toggleFullscreen(void)
{
    MONITORINFO mi;
    if (gbFullScreen == FALSE)
    {
        dwStyle = GetWindowLong(ghwnd, GWL_STYLE);
        if (dwStyle & WS_OVERLAPPEDWINDOW)
        {
            ZeroMemory((void *)&mi, sizeof(MONITORINFO));
            mi.cbSize = sizeof(MONITORINFO);

            if (GetWindowPlacement(ghwnd, &wpPrev) &&
                GetMonitorInfo(MonitorFromWindow(ghwnd, MONITORINFOF_PRIMARY), &mi))
            {
                SetWindowLong(ghwnd, GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW);
                SetWindowPos(ghwnd, HWND_TOP,
                             mi.rcMonitor.left,
                             mi.rcMonitor.top,
                             mi.rcMonitor.right - mi.rcMonitor.left,
                             mi.rcMonitor.bottom - mi.rcMonitor.top,
                             SWP_NOZORDER | SWP_FRAMECHANGED);
            }
        }
        // ShowCursor(FALSE);
    }
    else
    {
        SetWindowPlacement(ghwnd, &wpPrev);
        SetWindowLong(ghwnd, GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW);
        SetWindowPos(ghwnd, HWND_TOP, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER | SWP_NOZORDER | SWP_FRAMECHANGED);
        // ShowCursor(TRUE);
    }
}

int initialize(void)
{
    // Function declaration
    void resize(int, int);

    // Pixel format
    PIXELFORMATDESCRIPTOR pfd;
    int iPixelFormatIndex = 0;
    ZeroMemory((void *)&pfd, sizeof(PIXELFORMATDESCRIPTOR));

    pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 32;
    pfd.cDepthBits = 24;
    pfd.cStencilBits = 8;

    ghdc = GetDC(ghwnd);
    if (ghdc == NULL)
    {
        fprintf(gpFile, "GetDC function failed! \n");
        return (-1);
    }

    iPixelFormatIndex = ChoosePixelFormat(ghdc, &pfd);
    if (iPixelFormatIndex == 0)
    {
        fprintf(gpFile, "ChoosePixelFormat function failed! \n");
        return (-2);
    }

    if (SetPixelFormat(ghdc, iPixelFormatIndex, &pfd) == FALSE)
    {
        fprintf(gpFile, "SetPixelFormat function failed! \n");
        return (-3);
    }

    ghrc = wglCreateContext(ghdc);
    if (ghrc == NULL)
    {
        fprintf(gpFile, "wglCreateContext function failed! \n");
        return (-4);
    }

    if (wglMakeCurrent(ghdc, ghrc) == FALSE)
    {
        fprintf(gpFile, "wglMakeCurrent function failed! \n");
        return (-5);
    }

    printGLInfo();

    glShadeModel(GL_SMOOTH);
    glClearDepth(1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);

    glEnable(GL_TEXTURE_2D);

    glClearColor(clear_color.x, clear_color.y, clear_color.z, clear_color.w);

    resize(WIN_WIDTH, WIN_HEIGHT);

    IMGUI_initialize();

    endpointTrail.reserve(1024);

    numSegments = 2;
    for (int i = 0; i < MAX_SEGMENTS; ++i)
    {
        segments[i].freq = 1.0f + i;
        segments[i].radius = 10.0f;
    }
    segments[0].radius = 40.0f;
    segments[0].freq = 1.0f;
    segments[1].radius = 20.0f;
    segments[1].freq = 2.0f;

    return 0;
}

void display(void)
{
    ShowCursor(uiVisible);

    t += 0.01f * speedMultiplier;

    // clear
    glClearColor(clear_color.x, clear_color.y, clear_color.z, clear_color.w);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float maxRadius = 0.0f;
    for (int i = 0; i < numSegments; i++)
        maxRadius += segments[i].radius;

    float fovRad = 45.0f * 3.1415926f / 180.0f;
    float fitZ = (maxRadius * 1.2f) / tanf(fovRad * 0.5f);

    static vec3 cam = {0, 0, 0};

    if (followEndpoint && !endpointTrail.empty())
    {
        const vec3 &tip = endpointTrail.back();

        cam.x = cam.x * 0.90f + tip.x * 0.10f;
        cam.y = cam.y * 0.90f + tip.y * 0.10f;

        glTranslatef(-cam.x, -cam.y, -60.0f);
    }
    else
    {
        glTranslatef(0.0f, 0.0f, -(fitZ));
    }

    vec3 prev = {0, 0, 0};
    for (int i = 0; i < numSegments; ++i)
    {
        float r = segments[i].radius;
        float f = segments[i].freq;

        vec3 next = {
            prev.x + r * cosf(t * f),
            prev.y + r * sinf(t * f),
            0.0f};

        glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
        glDisable(GL_TEXTURE_2D);
        glLineWidth(2.0f);
        glColor3f(0.6f, 0.6f, 0.6f);

        glBegin(GL_LINES);
        glVertex3f(prev.x, prev.y, prev.z);
        glVertex3f(next.x, next.y, next.z);
        glEnd();

        glPopAttrib();
        prev = next;
    }

    vec3 finalPoint = prev;

    trailSampleCounter++;
    int interval = (trailSampleInterval < 1) ? 1 : trailSampleInterval;

    if ((trailSampleCounter % interval) == 0)
    {
        endpointTrail.push_back(finalPoint);

        if ((int)endpointTrail.size() > maxTrailPoints)
            endpointTrail.erase(endpointTrail.begin()); // remove oldest
    }

    if (!endpointTrail.empty())
    {
        glPushAttrib(GL_ENABLE_BIT | GL_POINT_BIT | GL_LINE_BIT | GL_CURRENT_BIT);
        glDisable(GL_TEXTURE_2D);

        glEnable(GL_LINE_SMOOTH);
        glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        // fading line
        glLineWidth(1.0f);
        glBegin(GL_LINE_STRIP);
        for (size_t i = 0; i < endpointTrail.size(); ++i)
        {
            float alpha = 1.0f - float(i) / float(endpointTrail.size());
            if (alpha < 0.4f)
                alpha = 0.4f;

            glColor4f(1.0f, 0.7f, 0.2f, alpha);
            glVertex3f(endpointTrail[i].x, endpointTrail[i].y, endpointTrail[i].z);
        }
        glEnd();

        // draw current endpoint
        glPointSize(6.0f);
        glColor4f(1, 1, 1, 1);
        glBegin(GL_POINTS);
        glVertex3f(finalPoint.x, finalPoint.y, finalPoint.z);
        glEnd();

        glDisable(GL_BLEND);
        glPopAttrib();
    }

    if (uiVisible)
        IMGUI_display();

    SwapBuffers(ghdc);
}
void update(void)
{
}

void printGLInfo(void)
{
    fprintf(gpFile, "OPENGL INFORMATION \n");
    fprintf(gpFile, "****************** \n");
    fprintf(gpFile, "OpenGl Vendor : %s \n", glGetString(GL_VENDOR));
    fprintf(gpFile, "OpenGl Renderer : %s \n", glGetString(GL_RENDERER));
    fprintf(gpFile, "OpenGl Version : %s \n", glGetString(GL_VERSION));
    fprintf(gpFile, "****************** \n");
    fflush(gpFile);
}

void resize(int width, int height)
{
    if (height <= 0)
        height = 1;
    glViewport(0, 0, width, height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 10000.0f);
}

void unintialize(void)
{
    if (gbFullScreen == TRUE)
    {
        toggleFullscreen();
        gbFullScreen = FALSE;
    }

    IMGUI_uninitialize();

    if (wglGetCurrentContext() == ghrc)
    {
        wglMakeCurrent(NULL, NULL);
    }
    if (ghrc)
    {
        wglDeleteContext(ghrc);
        ghrc = NULL;
    }
    if (ghdc)
    {
        ReleaseDC(ghwnd, ghdc);
        ghdc = NULL;
    }
    if (texture_smiley)
    {
        glDeleteTextures(1, &texture_smiley);
        texture_smiley = 0;
    }

    if (gpFile)
    {
        fprintf(gpFile, "Program terminated successfully \n");
        fclose(gpFile);
        gpFile = NULL;
    }

    if (ghwnd)
    {
        DestroyWindow(ghwnd);
        ghwnd = NULL;
    }
}

void IMGUI_initialize()
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

    ImGui::StyleColorsDark();

    ImGui_ImplWin32_Init(ghwnd);
    ImGui_ImplOpenGL2_Init();

    g_ImGuiInitialized = true;
}

void IMGUI_display()
{
    ImGui_ImplOpenGL2_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("Spirograph Controls");

    ImGui::Text("Animation");
    ImGui::SliderFloat("Speed Multiplier", &speedMultiplier, 0.0f, 5.0f);
    ImGui::Separator();

    // Camera
    ImGui::Text("Camera");
    ImGui::Checkbox("Follow Endpoint", &followEndpoint);
    ImGui::Separator();

    // Trail controls
    ImGui::Text("Trail");
    ImGui::SliderInt("Sample Interval", &trailSampleInterval, 1, 30);
    ImGui::SliderInt("Max Trail Points", &maxTrailPoints, 100, 200000);
    if (ImGui::Button("Clear Trail"))
    {
        clearTrail();
    }
    ImGui::Separator();

    // Segments
    ImGui::Text("Segments");
    ImGui::SliderInt("Num Segments", &numSegments, 1, MAX_SEGMENTS);
    for (int i = 0; i < numSegments; ++i)
    {
        ImGui::PushID(i);
        char header[32];
        sprintf(header, "Segment %d", i);
        if (ImGui::CollapsingHeader(header, ImGuiTreeNodeFlags_DefaultOpen))
        {
            char labelR[32], labelF[32];
            sprintf(labelR, "Radius %d", i + 1);
            sprintf(labelF, "Freq %d", i + 1);
            ImGui::SliderFloat(labelR, &segments[i].radius, 0.1f, 200.0f);
            ImGui::SliderFloat(labelF, &segments[i].freq, 0.0f, 20.0f);
        }
        ImGui::PopID();
    }

    ImGui::Separator();
    ImGui::Text("Tips: Press 'c' to clear trail. Press F to toggle fullscreen.");
    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL2_RenderDrawData(ImGui::GetDrawData());
}

void IMGUI_uninitialize()
{
    if (!g_ImGuiInitialized)
        return;
    ImGui_ImplOpenGL2_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    g_ImGuiInitialized = false;
}

void clearTrail()
{
    endpointTrail.clear();
    trailSampleCounter = 0;
}
