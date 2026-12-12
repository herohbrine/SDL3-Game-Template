#pragma once

#include <iostream> 
#include <type_traits>
#include <vector>
#include <memory>

#include <engine/misc/logger.hpp>

struct BaseTimer {
public:

    virtual ~BaseTimer() = default;

    virtual void update(float deltaTime) {

        time += deltaTime;

    }

    float time = 0.0f;

};

struct Timer : public BaseTimer {
private:
    float start = 0.0f;

public:
    Timer(float startTime = 0.0f) {
        
        time = startTime;
        start = startTime;

    }

    //getters
    float getTime() const {return time;}
    float getStart() const {return start;}

    //setters
    void restart(float newTime) {time = newTime;}
    void restart() {time = 0.0f;}
    void setStart(float newStart) {start = newStart;}
    void setStart() {start = 0.0f;}

};

struct StopWatch : public BaseTimer {
private:
    float start = 0.0f;
    float end = 0.0f;

public:
    StopWatch(float endTime, float startTime = 0.0f) {

        time = startTime;
        start = startTime;
        end = endTime;

    }

    //getters
    bool ended() const {return time >= end;}
    float getTime() const {return time;}
    float getEnd() const {return end;}
    float getStart() const {return start;}

    //setters   
    void restart(float newTime) {time = newTime;}
    void restart() {time = 0.0f;}
    void setTime(float newTime) {time = newTime;}
    void setEnd(float newEnd) {end = newEnd;}
    void setStart(float newStart) {start = newStart;}
    void setStart() {start = 0.0f;}

};

class Time {
public:
    Time() {
        
        timers.clear();

    };

    ~Time() {

        timers.clear();

    }

    template <typename T, typename... Args>
    T* make(Args&&... args) {
        
        static_assert(
            std::is_base_of_v<BaseTimer, T>,
            "Timer type must inherit from BaseTimer"
        );

        auto timer = std::make_unique<T>(std::forward<Args>(args)...);
        auto ptr = timer.get();

        timers.push_back(std::move(timer));

        return ptr;

    }

    void update(float deltaTime) {

        for (const auto& timer : timers) {

            timer->update(deltaTime);

        }

    }

private:

    std::vector<std::unique_ptr<BaseTimer>> timers;

};