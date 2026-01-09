#version 330

uniform vec2 resolution;
uniform float view_angle;
uniform vec2 cam_orient;
uniform vec3 cam_pos;
uniform vec3 light;
const float inf = 2000000000;
const int obj_num = 4;

struct Ray {
  vec3 direct;
  vec3 begin;
};
struct Flat {
  vec3 dot;
  vec3 norm;
  float dist;
  vec3 color;
};
struct Sph {
  vec3 pos;
  float radius;
  float dist;
  vec3 color;
};

float module(vec3 ray) {
  return sqrt(ray.x * ray.x + ray.y * ray.y + ray.z * ray.z);
}
vec3 normalize(vec3 ray) {
  return ray / module(ray);
}
vec3 Create_ray() {
  return normalize(vec3(
    1.0,
    2 * tan(view_angle / 2) * (0.5 - gl_FragCoord.x / resolution.x),
    2 * tan(view_angle / 2) * (gl_FragCoord.y / resolution.x - resolution.y / (2 * resolution.x))
  ));
}
vec3 Rotated(vec3 ray) {
  vec3 rotated;
  rotated.x = cos(cam_orient.x) * cos(cam_orient.y) * ray.x +
                                 -sin(cam_orient.y) * ray.y +
             -sin(cam_orient.x) * cos(cam_orient.y) * ray.z;
  rotated.y = cos(cam_orient.x) * sin(cam_orient.y) * ray.x +
                                  cos(cam_orient.y) * ray.y +
             -sin(cam_orient.x) * sin(cam_orient.y) * ray.z;
  rotated.z =                     sin(cam_orient.x) * ray.x +
                                  cos(cam_orient.x) * ray.z;
  return rotated;
}

int find_nearest(float arr[obj_num]) {
  int nearest = 0;
  for (int i = 1; i < obj_num; i++) {
    if (arr[nearest] > arr[i]) nearest = i;
  }
  return nearest;
}
vec3 sky_color(Ray ray) {
  vec3 sky = vec3(65 / 255.0, 105 / 256.0, 225 / 256.0);
  vec3 sun = vec3(0.5, 0.5, 0.1) * pow(max(0, dot(normalize(light), ray.direct)), 32);
  return vec3(sky + sun);
}

float find_sphere_dist(Ray ray, Sph sphere) {
  float closest = dot(sphere.pos - ray.begin, ray.direct);
  float dist = sqrt(dot(sphere.pos - ray.begin, sphere.pos - ray.begin) - closest * closest);
  if (dist > sphere.radius) return inf;
  float ray_len1 = closest - sqrt(sphere.radius * sphere.radius - dist * dist);
  float ray_len2 = closest + sqrt(sphere.radius * sphere.radius - dist * dist);
  if (ray_len1 <= 0 && ray_len2 <= 0) return inf;
  if (ray_len1 <= 0) return ray_len2;
  return ray_len1;
}
vec3 find_sphere_dot(Ray ray, Sph sphere) {
  return ray.begin + ray.direct * find_sphere_dist(ray, sphere);
}
vec3 sphere_norm_vec(Ray ray, Sph sphere) {
  vec3 norm = vec3(find_sphere_dot(ray, sphere) - sphere.pos) / sphere.radius;
  if (dot(ray.direct, norm) >= 0) return -norm;
  return norm;
}
vec3 _sphere_texture(Ray ray, Sph sphere) {
  vec3 norm = sphere_norm_vec(ray, sphere);
  float diffuse = pow(max(0, dot(normalize(light), norm)), 1) * 0.5;
  vec3 reflected = ray.direct - 2 * norm * dot(norm, ray.direct);
  float specular = pow(max(0, dot(normalize(light), reflected)), 6) * 0.5;
  return vec3(sphere.color * (diffuse + specular));
}

float find_flat_dist(Ray ray, Flat _flat) {
  if (dot(ray.direct, _flat.norm) == 0) {
    return inf;
  }
  float a = dot(_flat.dot - ray.begin, _flat.norm) / dot(ray.direct, _flat.norm);
  if (a <= 0) return inf;
  return a;
}
vec3 flat_cross_dot(Ray ray, Flat _flat) {
  float a = dot(_flat.dot - ray.begin, _flat.norm) / dot(ray.direct, _flat.norm);
  return ray.begin + a * ray.direct;
}
vec3 chess_flat_texture(Ray ray, Flat _flat) {
  vec3 red = vec3(220 / 256.0, 20 / 256.0, 60 / 256.0);
  vec3 green = vec3(40 / 256.0, 114 / 256.0, 51 / 256.0);
  vec3 cross = flat_cross_dot(ray, _flat);
  if (int(floor(cross.x)) % 2 == 0 && int(floor(cross.y)) % 2 == 0 ||
    int(floor(cross.x)) % 2 != 0 && int(floor(cross.y)) % 2 != 0) {
    return red * dot(_flat.norm, normalize(light));
  } else {
    return green * dot(_flat.norm, normalize(light));
  }
}

void main() {
  float mirror_coeff = 1;
  int nearest = 0;

  Ray ray = { Rotated(Create_ray()), cam_pos };
  Flat _flat = { vec3(0, 0, 0), vec3(0, 0, 1), inf, vec3(0, 0, 0) };
  Sph sphere = { vec3(5, 0, 2), 1, inf, vec3(1, 1, 0) };
  Sph sphere2 = { vec3(8, 2, 0), 10, inf, vec3(0, 0, 0) };
  Flat mirror = { vec3(-10, 0, 0), normalize(vec3(2, 1, 0)), inf, vec3(0, 0, 0) };

  _flat.dist = find_flat_dist(ray, _flat);
  sphere.dist = find_sphere_dist(ray, sphere);
  sphere2.dist = find_sphere_dist(ray, sphere2);
  mirror.dist = find_flat_dist(ray, mirror);

  float dist_arr[obj_num] = { _flat.dist, sphere.dist, sphere2.dist, mirror.dist };
  nearest = find_nearest(dist_arr);
  
  int iteration = 0;
  while (nearest == 3 || nearest == 2 && iteration < 30) {
    if (nearest == 3) {
      ray.begin = flat_cross_dot(ray, mirror);
      ray.direct -= 2 * mirror.norm * dot(mirror.norm, ray.direct);
      _flat.dist = find_flat_dist(ray, _flat);
      sphere.dist = find_sphere_dist(ray, sphere);
      sphere2.dist = find_sphere_dist(ray, sphere2);
      mirror.dist = inf;
      dist_arr[0] = _flat.dist;
      dist_arr[1] = sphere.dist;
      dist_arr[2] = sphere2.dist;
      dist_arr[3] = mirror.dist;
      mirror_coeff *= 0.8;
    }
    if (nearest == 2) {
      vec3 ray_begin = find_sphere_dot(ray, sphere2);
      vec3 norm = sphere_norm_vec(ray, sphere2);
      ray.begin = ray_begin;
      ray.direct -= 2 * norm * dot(norm, ray.direct);
      ray.begin += ray.direct * 0.01;
      _flat.dist = find_flat_dist(ray, _flat);
      sphere.dist = find_sphere_dist(ray, sphere);
      sphere2.dist = find_sphere_dist(ray, sphere2);
      mirror.dist = find_flat_dist(ray, mirror);
      dist_arr[0] = _flat.dist;
      dist_arr[1] = sphere.dist;
      dist_arr[2] = sphere2.dist;
      dist_arr[3] = mirror.dist;
      mirror_coeff *= 0.8;
    }
    nearest = find_nearest(dist_arr);
    iteration++;
  }
  
  
  vec3 color_arr[2] = { chess_flat_texture(ray, _flat), _sphere_texture(ray, sphere) };
  gl_FragColor = vec4(color_arr[nearest], mirror_coeff);
  if (dist_arr[nearest] == inf) gl_FragColor = vec4(sky_color(ray), mirror_coeff);
  if (iteration == 30) gl_FragColor = vec4(0, 0, 0, 0);
}