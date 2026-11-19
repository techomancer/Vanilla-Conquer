#pragma once
#include "wwkeyboard.h"

class WWKeyboardClassSDL2 : public WWKeyboardClass
{
public:
    WWKeyboardClassSDL2() :
        GameController(0),
        ControllerLeftXAxis(0),
        ControllerLeftYAxis(0),
        ControllerRightXAxis(0),
        ControllerRightYAxis(0),
        LastControllerTime(0),
        ControllerSpeedBoost(1),
        AnalogScrollActive(false),
        ScrollDirection(SDIR_NONE)
    {}

    virtual ~WWKeyboardClassSDL2();

    virtual void Fill_Buffer_From_System(void);
    virtual bool Is_Gamepad_Active();
    virtual void Open_Controller();
    virtual void Close_Controller();
    virtual bool Is_Analog_Scroll_Active();
    virtual unsigned char Get_Scroll_Direction();
    virtual KeyASCIIType To_ASCII(unsigned short key);

private:
    void Handle_Controller_Axis_Event(const SDL_ControllerAxisEvent& motion);
    void Handle_Controller_Button_Event(const SDL_ControllerButtonEvent& button);
    void Process_Controller_Axis_Motion();

    // used to convert user-friendly pointer speed values into more useable ones
#define CONTROLLER_SPEED_MOD 2000000.0f
    // bigger value correndsponds to faster pointer movement speed with bigger stick axis values
#define CONTROLLER_AXIS_SPEEDUP 1.03f
    // speedup value while the trigger is pressed
    enum { CONTROLLER_TRIGGER_SPEEDUP = 2 };

    enum
    {
        CONTROLLER_L_DEADZONE = 4000,
        CONTROLLER_R_DEADZONE = 6000,
        CONTROLLER_TRIGGER_R_DEADZONE = 3000
    };

    SDL_GameController* GameController;
    int16_t ControllerLeftXAxis;
    int16_t ControllerLeftYAxis;
    int16_t ControllerRightXAxis;
    int16_t ControllerRightYAxis;
    uint32_t LastControllerTime;
    float ControllerSpeedBoost;
    bool AnalogScrollActive;
    ScrollDirType ScrollDirection;
};
