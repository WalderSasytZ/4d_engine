#pragma warning(disable : 4996)
#include <iostream>
#include <SFML/Graphics.hpp>
using namespace sf;

const Vector2f window_size(1920, 1080);  // разрешение окна
const float fps = 60;                    // кадров в секунду
const float view_angle = 120;            // угол обзора
const float mouse_sens = 0.001;          // чувствительность мыши
const float cam_velocity = 3;            // скорость камеры

const float pi = 3.14159;
Vector3f light_vect(0.5, -0.75, 1);      // направление солнца
Vector2f cam_orient(0, pi / 6);          // spherical coord (theta, fi) - наклон камеры
Vector3f cam_pos(-4, -10, 1);            // decart coord - положение камеры
bool is_menu_mode = false;               // включен ли курсор

void CheckEvents(RenderWindow& window, Event& event) {
  while (window.pollEvent(event)) {

    // обработка закрытия окна
    if (event.type == Event::Closed) {
      window.close();
    }

    // обработка включения курсора
    if (event.type == Event::KeyPressed && event.key.code == Keyboard::Escape) {
      is_menu_mode = !is_menu_mode;
      Mouse::setPosition(Vector2i(window.getSize().x / 2, window.getSize().y / 2), window);
      window.setMouseCursorVisible(is_menu_mode);
    }

    // обработка движений мыши для поворота камерой
    if (event.type == Event::MouseMoved && !is_menu_mode) {
      Vector2i mouse_pos = Mouse::getPosition(window);
      mouse_pos.x -= window.getSize().x / 2;
      mouse_pos.y -= window.getSize().y / 2;
      cam_orient.x -= mouse_sens * mouse_pos.y;
      cam_orient.y -= mouse_sens * mouse_pos.x;
      if (cam_orient.x >  pi / 2) cam_orient.x =  pi / 2;  // ограничение на вертикальное вращение
      if (cam_orient.x < -pi / 2) cam_orient.x = -pi / 2;  //
      Mouse::setPosition(Vector2i(window.getSize().x / 2, window.getSize().y / 2), window);
    }
  }
}
void MoveCam() {
  if (Keyboard::isKeyPressed(Keyboard::Key::W)) {
    cam_pos.x += cam_velocity / fps * cos(cam_orient.y);
    cam_pos.y += cam_velocity / fps * sin(cam_orient.y);
  }
  if (Keyboard::isKeyPressed(Keyboard::Key::S)) {
    cam_pos.x -= cam_velocity / fps * cos(cam_orient.y);
    cam_pos.y -= cam_velocity / fps * sin(cam_orient.y);
  }
  if (Keyboard::isKeyPressed(Keyboard::Key::A)) {
    cam_pos.x -= cam_velocity / fps * sin(cam_orient.y);
    cam_pos.y += cam_velocity / fps * cos(cam_orient.y);
  }
  if (Keyboard::isKeyPressed(Keyboard::Key::D)) {
    cam_pos.x += cam_velocity / fps * sin(cam_orient.y);
    cam_pos.y -= cam_velocity / fps * cos(cam_orient.y);
  }
  if (Keyboard::isKeyPressed(Keyboard::Key::Space)) {
    cam_pos.z += cam_velocity / fps;
  }
  if (Keyboard::isKeyPressed(Keyboard::Key::LShift)) {
    cam_pos.z -= cam_velocity / fps;
  }
}

int main() {

  Shader shader;
  shader.loadFromFile("fragment_shader.h", Shader::Fragment);
  shader.setUniform("resolution", window_size);
  shader.setUniform("light", light_vect);
  shader.setUniform("view_angle", view_angle * pi / 180);

  RectangleShape screen;
  screen.setPosition(0, 0);
  screen.setSize(window_size);
    
  ContextSettings settings;
  settings.antialiasingLevel = 8;
  
  RenderWindow window(VideoMode(window_size.x, window_size.y), "4D", Style::Close, settings);
  window.setMouseCursorVisible(false);  
  Mouse::setPosition(Vector2i(window.getSize().x / 2, window.getSize().y / 2), window);
  Event event;

  while (window.isOpen()) {
    CheckEvents(window, event);
    MoveCam();
    shader.setUniform("cam_orient", cam_orient);
    shader.setUniform("cam_pos", cam_pos);

    window.clear();
    window.draw(screen, &shader);
    window.display();
    sleep(seconds(1 / fps));
  }
}