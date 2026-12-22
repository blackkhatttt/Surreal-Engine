#pragma once

#include <algorithm>
#include <cstdint>
#include <functional>
#include <typeindex>
#include <unordered_map>
#include <utility>
#include <vector>

namespace Surreal
{
    class EventDispatcher final
    {
    public:
        using ListenerId = std::uint64_t;

        template<typename Event>
        ListenerId Subscribe(std::function<void(const Event&)> callback)
        {
            const ListenerId id = ++m_nextListenerId;
            auto& listeners = m_listeners[std::type_index(typeid(Event))];

            listeners.push_back(Entry{
                id,
                [handler = std::move(callback)](const void* event)
                {
                    handler(*static_cast<const Event*>(event));
                }
            });

            return id;
        }

        template<typename Event, typename Callback>
        ListenerId Subscribe(Callback&& callback)
        {
            return Subscribe<Event>(
                std::function<void(const Event&)>(std::forward<Callback>(callback)));
        }

        void Unsubscribe(ListenerId id)
        {
            for (auto& [eventType, listeners] : m_listeners)
            {
                (void)eventType;
                std::erase_if(listeners, [id](const Entry& entry)
                {
                    return entry.id == id;
                });
            }
        }

        template<typename Event>
        void Publish(const Event& event) const
        {
            const auto found = m_listeners.find(std::type_index(typeid(Event)));
            if (found == m_listeners.end())
            {
                return;
            }

            // Copy before dispatch so listeners may subscribe/unsubscribe safely.
            const auto listeners = found->second;
            for (const Entry& entry : listeners)
            {
                entry.invoke(&event);
            }
        }

        void Clear() noexcept
        {
            m_listeners.clear();
        }

    private:
        struct Entry
        {
            ListenerId id;
            std::function<void(const void*)> invoke;
        };

        ListenerId m_nextListenerId = 0;
        std::unordered_map<std::type_index, std::vector<Entry>> m_listeners;
    };
}
