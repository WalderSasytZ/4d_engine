#version 330

uniform vec2 resolution;
uniform float view_angle;
uniform vec2 cam_orient;
uniform vec3 cam_pos;
uniform vec3 light;
const float inf = 2147483647;

dl = 0.01;

struct Ray {
    vec3 pos;
    vec3 direction;
};
struct Flat {
    vec3 pos;
    vec3 norm;
};
struct Sphere {
    vec3 pos;
    float radius;
};
struct BlackHole {
    vec3 pos;
    float radius;
};
struct ImpactResult {
    bool is_impact;
    vec4 color;
};

float square(float a) { return a * a;  }
float square(vec3 vec) { return dot(vec, vec); }
float module(vec3 vec) { return sqrt(dot(vec, vec)); }
vec3 normalize(vec3 vec) { return vec / module(vec); }
vec3 vectorForPixel() {
  return normalize(vec3(
    1.0,
    2 * tan(view_angle / 2) * (0.5 - gl_FragCoord.x / resolution.x),
    2 * tan(view_angle / 2) * (gl_FragCoord.y / resolution.x - resolution.y / (2 * resolution.x))
  ));
}
vec3 rotateVectorToCameraOrientation(vec3 vec) {
    return
        vec3(
            cos(cam_orient.x) * cos(cam_orient.y) * vec.x +
                               -sin(cam_orient.y) * vec.y +
           -sin(cam_orient.x) * cos(cam_orient.y) * vec.z
        ,
            cos(cam_orient.x) * sin(cam_orient.y) * vec.x +
                                cos(cam_orient.y) * vec.y +
           -sin(cam_orient.x) * sin(cam_orient.y) * vec.z
        ,
                                sin(cam_orient.x) * vec.x +
                                cos(cam_orient.x) * vec.z
        );
}

vec3 sky_color(Ray ray) {
    vec3 sky = vec3(65 / 255.0, 105 / 256.0, 225 / 256.0);
    vec3 sun = vec3(0.5, 0.5, 0.1) * pow(max(0, dot(normalize(light), ray.direct)), 32);
    return vec3(sky + sun);
}
/*
vec3 chess_flat_texture(Ray ray, Flat _flat) {
  vec3 red = vec3(220 / 256.0, 20 / 256.0, 60 / 256.0);
  vec3 green = vec3(40 / 256.0, 114 / 256.0, 51 / 256.0);
}
*/

ImpactResult impactWithFlat(Flat flat, vec3 prev_point, vec3 next_point) {
    is_impact = dot(prev_point - flat.pos, flat.norm) * dot(next_point - flat.pos, flat.norm) <= 0;
    if (is_impact) {
        color = 
    } else {
        color = vec4(0, 0, 0, 0);
    }
}
bool impactWithSphere(Sphere sph, vec3 prev_point, vec3 next_point) {
    float prev_cent_dist2 = square(prev_point - sph.pos) - sph.radius * sph.radius;
    float next_cent_dist2 = square(next_point - sph.pos) - sph.radius * sph.radius;

}

void main() {

    BlackHole bh = { vec3(0,0,0), 1.0 };

    Ray pixelRay = {
        cam_pos,
        rotateVectorToCameraOrientation(vectorForPixel())
    };

    vec3 ray_pos = pixelRay.pos;
    vec3 ray_speed = pixelRay.direction;
    float ang_momentum_around_bh = ...;

    int iteration = 0;
    while (iteration < 1000) {
        ray_speed += 1.5 * bh.radius * ang_momentum_around_bh * ang_momentum_around_bh / square(square(bh.pos - ray_pos)) * (bh.pos - ray_pos) * dl;
        ray_pos += ray_speed * dl;
    }

    gl_FragColor = vec4(127.0 / 256, 127.0 / 256, 127.0 / 256, 1);
}