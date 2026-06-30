#pragma once

#include "math/rect.hpp"
#include <nds.h>
#include <functional>
#include <string>
#include <unordered_map>

namespace Gui
{
    struct Element
    {
        Recti                 rect;
        std::string           text;
        std::function<void()> function;
    };

    struct InternalElement
    {
        uint64_t id     = 0;
        bool     active = false;
        Element  user_data;
    };

    class Context
    {
    public:
        void CreateButton(const std::string& id, const Element& element);
        void Update();
        void Draw();

    protected:
        std::vector<std::pair<Element, int>> elements;
    };
};

namespace Gui
{
    inline void Context::CreateButton(const std::string& id, const Element& element)
    {
        elements.emplace_back(element, std::hash<std::string> {}(id));
    }
    inline void Context::Update()
    {
        auto keys_up = keysUp();

        touchPosition touch_pos = {0};
        touchRead(&touch_pos);
		Vec2i tp(touch_pos.px, touch_pos.py);

        for (auto& element : elements)
        {
			bool is_touch_released = keys_up & KEY_TOUCH;
			if(is_touch_released && element.first.rect.Contains(tp))
			{
				element.first.function();
			}

        }
    }
    inline void Context::Draw()
    {
    }
}
