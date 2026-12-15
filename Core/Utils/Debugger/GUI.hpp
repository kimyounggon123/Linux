#ifndef GUI_H
#define GUI_H

#include <cwchar>
#include <clocale>
#include <cstdio>

#include <iostream>
#include <string>
#include <cstring>
#include "../Containor/Containors.hpp"
#include "../Math/Vectors.hpp"

using Resolution = IVector2<uint32_t>;
using Position = IVector2<uint32_t>;

class Window
{
public:
    struct UI
    {
        bool isValid;
        uint32_t UI_ID;

        Position local_pos; // local pos
        Resolution resolution;

        std::string content;
        std::wstring w_content;
        UI();

        UI(uint32_t UI_ID, const Position& local_pos, const std::string& content = "");
        UI(uint32_t UI_ID, const Position& local_pos, const std::wstring& w_content = L"");
    };

private:
    bool isValid;
    bool useTitle;

    Position pos;
    Resolution resolution;

    uint32_t nextID;
    ElementRegistry<uint32_t, UI> UIRegistry;
    UI* titleUI;
public:
    Window(const Position& pos, const Resolution& resolution, bool useTitle);
    ~Window();

    void CreateTitle(const std::string& title);
    UI* CreateUI(const Position& local_pos, const std::string& log = "");
    UI* CreateUI(const Position& local_pos, const std::wstring& wlog = L"");
    std::vector<UI*>& GetUIList();

    const Position GetPos() const {return pos;}
    void SetPos(const Position pos) {this->pos = pos;}
    const Position GetResolution() const {return resolution;}

    bool IsValid() const {return isValid;}
    void SetValid(bool turn) {isValid = turn;}
};

class Canvas
{
    bool isRunning;
    Position resolution;
    
    int pageSize; // 페이지의 실제 사이즈 ((x + 1) * y)

    uint32_t nextID;
    ElementRegistry<uint32_t, Window> windows;
    
    bool useWCHARCanvas;
    char* canvas;
    wchar_t* w_canvas;
    
    void ResetCanvas();

    void Delete();
    bool Create();

    void RenderFence(Window& window);
    void RenderUI(Window& window);
    void RenderWindows(bool onlyUIRender);

    void InsertUI(const Window::UI& ui, const Position& windowPos);
public:
    Canvas(const Position& resolution, bool useWCHARCanvas);
    ~Canvas();

    bool Initialize();
    Window* CreateWindow(const Position& pos, const Resolution& resolution, const std::string& title = "");
    
    void Render(bool onlyUIRender = false);
    const uint32_t GetFirstDimentionIndex(const uint32_t x, const uint32_t y);
    const Resolution& GetResolution() const {return resolution;}
};



// class GUI
// {
//     Canvas canvas;
// public:
//     GUI(const Resolution& resolution);
//     ~GUI();    
//     bool Initialize();

//     void Render() {canvas.Render();}
// };
#endif