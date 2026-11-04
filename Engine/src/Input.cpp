#include <Neo/Input.h>  
#include <SDL3/SDL.h>  

namespace neo {  

   SDL_Scancode ToScancode(neo::Key key)  
   {  
       switch (key)  
       {  
       case neo::Key::Left:   return SDL_SCANCODE_A;  
       case neo::Key::Right:  return SDL_SCANCODE_D;  
       case neo::Key::Up:     return SDL_SCANCODE_W;  
       case neo::Key::Down:   return SDL_SCANCODE_S;  
       case neo::Key::Space:  return SDL_SCANCODE_SPACE;  
       case neo::Key::Escape: return SDL_SCANCODE_ESCAPE;  
       }  

       return SDL_SCANCODE_UNKNOWN;  
   }  

   void Input::Update() noexcept  
   {  
       const bool* currentKeyState = SDL_GetKeyboardState(nullptr);  

       for (int i = 0; i < SDL_SCANCODE_COUNT; ++i)  
       {  
           prevKeystate_[i] = currentKeyState[i];  
       }  
   }  

   bool Input::IsKeyDown(Key key) const noexcept  
   {  
       const bool* current = SDL_GetKeyboardState(nullptr);  
       return current[ToScancode(key)];  
   }  

   bool Input::IsKeyPressed(Key key) const noexcept  
   {  
       const bool* current = SDL_GetKeyboardState(nullptr);  

       return current[ToScancode(key)] && !prevKeystate_[ToScancode(key)];  
   }  

   bool Input::IsKeyReleased(Key key) const noexcept  
   {  
       const bool* currentKeyState = SDL_GetKeyboardState(nullptr);  

       return !currentKeyState[ToScancode(key)] && prevKeystate_[ToScancode(key)];  
   }  

}