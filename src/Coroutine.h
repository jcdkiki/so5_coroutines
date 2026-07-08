#ifndef COROUTINE_H
#define COROUTINE_H

#include <so_5/all.hpp>
#include <coroutine>
#include <utility>
#include <atomic>
#include <tuple>

struct AgentCoroutine {
    struct promise_type {
        AgentCoroutine get_return_object() {
            return AgentCoroutine{std::coroutine_handle<promise_type>::from_promise(*this)};
        }
        std::suspend_never initial_suspend() { return {}; }
        std::suspend_never final_suspend() noexcept { return {}; }
        void return_void() {}
        void unhandled_exception() { std::terminate(); }
    };

    std::coroutine_handle<promise_type> handle;

    AgentCoroutine() : handle(nullptr) {}
    AgentCoroutine(std::coroutine_handle<promise_type> h) : handle(h) {}
    ~AgentCoroutine() { if (handle) handle.destroy(); }

    AgentCoroutine(const AgentCoroutine&) = delete;
    AgentCoroutine& operator=(const AgentCoroutine&) = delete;
    AgentCoroutine(AgentCoroutine&& other) noexcept : handle(other.handle) { other.handle = nullptr; }
    AgentCoroutine& operator=(AgentCoroutine&& other) noexcept {
        if (this != &other) {
            if (handle) handle.destroy();
            handle = other.handle;
            other.handle = nullptr;
        }
        return *this;
    }
};

class CoroutinedAgent : public so_5::agent_t {
    AgentCoroutine coroutine;

protected:
    void set_coroutine(AgentCoroutine&& coro) {
        coroutine = std::move(coro);
    }

    template<class Message>
    struct async_wait_awaiter {
        so_5::mbox_t mbox;
        so_5::agent_t* agent;
        Message message;

        bool await_ready() noexcept { return false; }

        void await_suspend(std::coroutine_handle<> h) {
            agent->so_subscribe(mbox)
                .event([h, this](const Message& msg) {
                    message = msg;
                    agent->so_drop_subscription<Message>(mbox);
                    h.resume();
                });
        }

        Message await_resume() { return message; }
    };

public:
    using so_5::agent_t::agent_t;

    template<class Message, class Handler>
    struct WaitEvent {
        using MessageType = Message;
        so_5::mbox_t mbox;
        Handler handler;
    };

    template<class... Events>
    struct async_wait_any_awaiter {
        so_5::agent_t* agent;
        std::tuple<Events...> events;
        std::coroutine_handle<> handle;
        std::atomic<bool> resumed{false};

        template<size_t I>
        void setup_subscription() {
            if constexpr (I < sizeof...(Events)) {
                auto& event = std::get<I>(events);
                using EventType = typename std::tuple_element<I, std::tuple<Events...>>::type;
                using MessageType = typename EventType::MessageType;

                agent->so_subscribe(event.mbox).event([this, handler = event.handler, event_mbox = event.mbox, index = I](const MessageType& msg) {
                    bool expected = false;
                    if (resumed.compare_exchange_strong(expected, true)) {
                        cleanup<sizeof...(Events)>();
                        handler(msg);
                        handle.resume();
                    }
                });

                setup_subscription<I + 1>();
            }
        }

        template<size_t I>
        void cleanup() {
            if constexpr (I > 0) {
                auto& event = std::get<I - 1>(events);
                using EventType = typename std::tuple_element<I - 1, std::tuple<Events...>>::type;
                using MessageType = typename EventType::MessageType;
                agent->so_drop_subscription<MessageType>(event.mbox);
                cleanup<I - 1>();
            }
        }

        bool await_ready() noexcept { return false; }

        void await_suspend(std::coroutine_handle<> h) {
            handle = h;
            setup_subscription<0>();
        }

        void await_resume() noexcept {}
    };

    template<class Message>
    async_wait_awaiter<Message> async_wait(so_5::mbox_t mbox) {
        return async_wait_awaiter<Message>{mbox, this};
    }

    template<class Message, class Handler>
    WaitEvent<Message, Handler> MakeWaitEvent(so_5::mbox_t mbox, Handler handler) {
        return WaitEvent<Message, Handler>{mbox, handler};
    }

    template<class... Events>
    auto async_wait_any(Events... events) {
        return async_wait_any_awaiter<Events...>{this, std::make_tuple(events...)};
    }
};

#endif