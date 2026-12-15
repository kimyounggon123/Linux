#include "GUI.hpp"

Window::UI::UI():
    isValid(true), UI_ID(0), local_pos{0,0}, content(""), w_content(L"")
{}

Window::UI::UI(uint32_t UI_ID, const Position& local_pos, const std::string& content):
    isValid(true), UI_ID(UI_ID), local_pos(local_pos), content(content), w_content(L"")
{
    resolution = {static_cast<uint32_t>(content.length()), 1};
}
Window::UI::UI(uint32_t UI_ID, const Position& local_pos, const std::wstring& w_content):
    isValid(true), UI_ID(UI_ID), local_pos(local_pos), content(""), w_content(w_content)  
{
    resolution = {static_cast<uint32_t>(w_content.length()), 1};
}



Window::Window(const Position& pos, const Resolution& resolution, bool useTitle):
    isValid(true), pos(pos), resolution(resolution), useTitle(useTitle), titleUI(nullptr),
    nextID(0)
{}
Window::~Window()
{}

void Window::CreateTitle(const std::string& title)
{
    if (!useTitle) return;
    uint32_t titleSize = title.size(); 
    Position titlePos = { static_cast<uint32_t>((resolution.x / 2) - (titleSize / 2)) , 1};
    titleUI = CreateUI(titlePos, title);
}

Window::UI* Window::CreateUI(const Position& local_pos, const std::string& log)
{
    std::unique_ptr<UI> ui = std::make_unique<UI>(nextID, local_pos, log);
    UI* ptr = ui.get();
    if (!UIRegistry.AddElement(nextID, std::move(ui))) return nullptr;
    nextID++;
    return ptr;
}
Window::UI* Window::CreateUI(const Position& local_pos, const std::wstring& wlog)
{
    std::unique_ptr<UI> ui = std::make_unique<UI>(nextID, local_pos, wlog);
    UI* ptr = ui.get();
    if (!UIRegistry.AddElement(nextID, std::move(ui))) return nullptr;
    nextID++;
    return ptr;   
}

std::vector<Window::UI*>& Window::GetUIList() { return UIRegistry.GetObjects(); }

const char edgePlus = '+';
const char edgeVertical = '|';
const char edgeHorizontal = '-';
const char edge = '#';

const wchar_t wedge = L'#'; //L'\u25A0'; // ■

Canvas::Canvas(const Position& resolution, bool useWCHARCanvas): 
    isRunning(true),
    resolution(resolution), pageSize((resolution.x + 1) * resolution.y),
    nextID(0),
    canvas(nullptr), w_canvas(nullptr), useWCHARCanvas(useWCHARCanvas)
{
    // cmd clear
    printf("\033[2J\033[H");
    printf("\033[?25l");  // Cursor invisible 
}
Canvas::~Canvas()
{
    Delete();

    printf("\033[?25h"); // 커서 표시
    printf("\033[%d;1H", resolution.y + 1);
    printf("\n");

    fflush(stdout);
}

void Canvas::ResetCanvas()
{
    bool checkPageSize = false;
    if (useWCHARCanvas)
    {
        wmemset(w_canvas, checkPageSize ? L'0' : L' ', pageSize);
        for (int i = 0; i < resolution.y; i++) 
        {   
            w_canvas[GetFirstDimentionIndex(resolution.x, i)] = L'\n';
        }
        w_canvas[pageSize] = L'\0';
    }
    else
    {
        memset(canvas, checkPageSize ? '0' : ' ', pageSize);
        for (int i = 0; i < resolution.y; i++) 
        {   
            canvas[GetFirstDimentionIndex(resolution.x, i)] = '\n';
        }
        canvas[pageSize] = '\0';
    }
}

void Canvas::Delete()
{
    if (canvas != nullptr)
    {
        delete[] canvas;
        canvas = nullptr;
    }
    if (w_canvas != nullptr)
    {
        delete[] w_canvas;
        w_canvas = nullptr;
    }
}
bool Canvas::Create()
{
    if (useWCHARCanvas) w_canvas = new wchar_t[pageSize + 1];
    else canvas = new char[pageSize + 1];  
    ResetCanvas();
    return true;
}

Window* Canvas::CreateWindow(const Position& pos, const Resolution& resolution, const std::string& title)
{
    std::unique_ptr<Window> ui = std::make_unique<Window>(pos, resolution, title == "" ? false : true);
    Window* ptr = ui.get();
    if (!windows.AddElement(nextID, std::move(ui))) return nullptr;
    ptr->CreateTitle(title);
    nextID++;
    return ptr;   
}

bool Canvas::Initialize()
{
    setlocale(LC_ALL, "");
    Delete();
    Create();

    fflush(stdout);
    return true;
}


void Canvas::InsertUI(const Window::UI& ui, const Position& windowPos)
{
    Position pos = windowPos + ui.local_pos;
    if (pos.x < 0 || pos.x >= resolution.x || pos.y < 0 || pos.y >= resolution.y) 
    {
        //throw std::runtime_error("ui size error!");
        return;
    }
    const int startIndex = GetFirstDimentionIndex(pos.x, pos.y); //row * (resolution.x + 1) + col;
    const int available = resolution.x - pos.x;
    if (useWCHARCanvas)
    {
        const int textLength = static_cast<int>(std::min(ui.w_content.size(), static_cast<size_t>(available)));
        wmemcpy(&w_canvas[startIndex], ui.w_content.data(), textLength);
    }

    else
    {
        const int textLength = static_cast<int>(std::min(ui.content.size(), static_cast<size_t>(available)));
        memcpy(&canvas[startIndex], ui.content.data(), textLength);
    }
}

void Canvas::RenderUI(Window& window)
{
    std::vector<Window::UI*>& uiList = window.GetUIList();
    for (auto* ui: uiList)
    {
        if (ui == nullptr || !ui->isValid) 
        {
            //throw std::runtime_error("ui is invalid!");
            continue;
        }
        InsertUI(*ui, window.GetPos());   
    }
}

void Canvas::RenderFence(Window& window)
{
    uint32_t startX = std::min(window.GetPos().x, resolution.x);
    uint32_t endX = std::min(window.GetPos().x + window.GetResolution().x - 1, resolution.x - 1);

    uint32_t startY = std::min(window.GetPos().y, resolution.y);
    uint32_t endY = std::min(window.GetPos().y + window.GetResolution().y - 1, resolution.y - 1);
    
    if (useWCHARCanvas)
    {
        for (uint32_t y = startY; y <= endY; ++y)
        {
            w_canvas[GetFirstDimentionIndex(startX, y)] = wedge;
            w_canvas[GetFirstDimentionIndex(endX, y)] = wedge;
            if (y == startY || y == endY) wmemset(&w_canvas[GetFirstDimentionIndex(startX, y)], wedge, endX - startX + 1);
        }
    }
    else
    {

        for (uint32_t y = startY; y <= endY; ++y)
        {
            canvas[GetFirstDimentionIndex(startX, y)] = edgeVertical;
            canvas[GetFirstDimentionIndex(endX, y)] = edgeVertical;
            if (y == startY || y == endY) memset(&canvas[GetFirstDimentionIndex(startX, y)], edgeHorizontal, endX - startX + 1);
        }
        
        canvas[GetFirstDimentionIndex(startX, startY)] = edgePlus;
        canvas[GetFirstDimentionIndex(endX, startY)] = edgePlus;
        canvas[GetFirstDimentionIndex(startX, endY)] = edgePlus;
        canvas[GetFirstDimentionIndex(endX, endY)] = edgePlus;        
    }
}


void Canvas::RenderWindows(bool onlyUIRender)
{
    //ResetCanvas(false);
    std::vector<Window*>& windowList = windows.GetObjects();
    for (auto* window : windowList)
    {
        if (window == nullptr || !window->IsValid()) continue;
        RenderUI(*window);
        if (!onlyUIRender) RenderFence(*window);
        //RenderUI(*window);
    }   
}

void Canvas::Render(bool onlyUIRender)
{
    ResetCanvas();
    RenderWindows(onlyUIRender);

    // cmd clear
    if (useWCHARCanvas)
    {
        wprintf(L"\033[H"); 
        wprintf(L"%ls", w_canvas);  
    }
    else 
    {
        printf("\033[H");
        printf("%s", canvas);   
    }

    fflush(stdout);
}   


const uint32_t Canvas::GetFirstDimentionIndex(const uint32_t x, const uint32_t y) 
{ return y * (resolution.x + 1) + x; }