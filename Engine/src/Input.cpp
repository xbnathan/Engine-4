#include <engine4/Input.h>  
#include <SDL3/SDL.h>  

namespace engine4 {  

   SDL_Scancode ToScancode(engine4::Key key)  
   {  
       switch (key)  
       {  
       case engine4::Key::Left:   return SDL_SCANCODE_A;  
       case engine4::Key::Right:  return SDL_SCANCODE_D;  
       case engine4::Key::Up:     return SDL_SCANCODE_W;  
       case engine4::Key::Down:   return SDL_SCANCODE_S;  
       case engine4::Key::Space:  return SDL_SCANCODE_SPACE;  
       case engine4::Key::Escape: return SDL_SCANCODE_ESCAPE;  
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