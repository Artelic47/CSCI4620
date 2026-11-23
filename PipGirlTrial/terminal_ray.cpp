/*
* Pip Girl Terminal - Ray Tracing
* Creates a simple 3D terminal using boxes and camera rays
* Reuses vector math, ray intersections, and lighting-
* concepts from my Minecraft-esque torch project 
*/

#include <iostream>
#include <fstream>
#include <cmath>
#include <algorithm>
using namespace std;

const int WIDTH = 500;
const int HEIGHT = 400;

// simple 3D vector
struct Vec{
    double x, y, z;

    Vec operator+(Vec b) const{
        return {x+b.x, y+b.y, z+b.z};
    }
    
    Vec operator-(Vec b) const{
        return {x-b.x, y-b.y, z-b.z};
    }

    Vec operator*(double s) const{
        return {x*s, y*s, z*s};
    }
};

double dot(Vec a, Vec b) {
    return a.x*b.x + a.y*b.y + a.z*b.z;
}

Vec cross(Vec a, Vec b) {
    return {
        a.y*b.z - a.z*b.y,
        a.z*b.x - a.x*b.z,
        a.x*b.y - a.y*b.x
    };
}

Vec normalize(Vec v){
    double length = sqrt(dot(v, v));
    return v * (1.0 / length);
}

// box has min corner, max corner, and color
struct Box {
    Vec min, max, color;
};

Box objects[] = {
    // Main body
    {{-2, -0.5, -1.5}, {2, 0.5, 1.5}, {0.30, 0.33, 0.32}},

    // Green screen (front)
    {{-1.6, -0.61, -0.2}, {1.6, -0.51, 1.1}, {0.03, 0.90, 0.12}},
};

const int COUNT = sizeof(objects) / sizeof(objects[0]);

// where a ray enters the box
bool intersect(Vec origin, Vec direction, Box box, double &distance, Vec &normal) {
    double nearT = -1e30;
    double farT = 1e30;
    Vec nearNormal = {0,0,0};

    for (int axis = 0; axis < 3; axis++) {
        double o = axis == 0 ? origin.x: axis == 1 ? origin.y : origin.z;

        double d = axis == 0 ? direction.x: axis == 1 ? direction.y: direction.z;

        double low = axis == 0 ? box.min.x : axis == 1 ? box.min.y : box.min.z;

        double high = axis == 0 ? box.max.x : axis == 1 ? box.max.y : box.max.z;

        if (fabs(d) < 0.000001) {
            if (o < low || o > high) return false;
            continue;
        }

        double t1 = (low-o)/d;
        double t2 = (high-o)/d;

        Vec n = {0,0,0};
        if (axis == 0) n.x = -1;
        if (axis == 1) n.y = -1;
        if (axis == 2) n.z = -1;

        if (t1 > t2) {
            swap(t1,t2);
            n = n * -1;
        }

        if (t1 > nearT) {
            nearT = t1;
            nearNormal = n;
        }

        farT = min(farT, t2);
        if (nearT > farT) return false;
    }

    if (nearT <= 0.0001) return false;

    distance = nearT;
    normal = nearNormal;
    return true; 
}

int main() {
    ofstream image("terminal_ray.ppm");
    if (!image) {
        cerr << "Could not create output file.\n";
        return 1;
    }

    image << "P3\n" << WIDTH << " " << HEIGHT << "\n255\n";

    // Camera looking toward terminal
    Vec camera = {4,-8,3};
    Vec forward = normalize(Vec{0,0,0} - camera);
    Vec right = normalize(cross(forward, {0,0,1}));
    Vec up = cross(right, forward);

    Vec light = normalize({-0.5, -1, 1});

    // casting one ray through each pixel
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double u = (2.0*x/WIDTH-1.0)*1.5;
            double v = (1.0-2.0*y/HEIGHT)*1.2;

            Vec direction = normalize(
                forward + right*u + up*v
            );

            double closest = 1e30;
            Vec color = {0.04, 0.06, 0.05};

            // closest box hit
            for (int i = 0; i < COUNT; i++) {
                double t;
                Vec normal;

                if (intersect(camera,direction,objects[i],t,normal) && t < closest) {
                    closest = t;

                    // Simple diffuse lighting
                    double brightness = max(0.0,dot(normal,light));
                    brightness = 0.25 + 0.75*brightness;

                    color = objects[i].color * brightness;
                }
            }

            // Convert RBG values to 0-255
            int r = int(min(1.0,color.x)*255);
            int g = int(min(1.0,color.y)*255);
            int b = int(min(1.0,color.z)*255);

            image << r << " " << g << " " << b << "\n";
        }
    }

    image.close();
    cout << "Created terminal_ray.ppm\n";
    return 0;
}