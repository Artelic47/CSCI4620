/*
* Pip Girl Terminal - Ray Tracing
* Creates a simple 3D terminal using boxes and camera rays
* Reuses vector math, ray intersections, and lighting-
* concepts from my Minecraft-esque torch project
*/

#include <iostream> // allows printing to terminal
#include <fstream> // allows writing rendered image to file
#include <cmath> // provides mathematical functions such as sqrt() and fabs()
#include <algorithm> // provides min(), max(), swap()
using namespace std; // allows standard library names without std::

const int WIDTH = 500; // image is 500 pixels in width
const int HEIGHT = 400; // image is 400 pixels in height

// simple 3D vector using (x, y, z)
struct Vec{ // adds two vectors together
    double x, y, z;

    Vec operator+(Vec b) const{ // adds each matching coordinate
        return {x+b.x, y+b.y, z+b.z};
    }

    Vec operator-(Vec b) const{ // subtracts one vector from another
        return {x-b.x, y-b.y, z-b.z};
    }

    Vec operator*(double s) const{ // Multiples a vector by scalar
        return {x*s, y*s, z*s}; // Scales all three coordinates
    }
};

double dot(Vec a, Vec b) { // calculates the dot product of two vectors
    return a.x*b.x + a.y*b.y + a.z*b.z; // multiplies matching components and adds the results
}

Vec cross(Vec a, Vec b) { // calculates the cross product of two vectors
    return { // returns a vector perpendicular to both inputs
        a.y*b.z - a.z*b.y,
        a.z*b.x - a.x*b.z,
        a.x*b.y - a.y*b.x
    };
}

Vec normalize(Vec v){ // changes a nonzero vector to have a length of one
    double length = sqrt(dot(v, v)); // finds the vector's length using the dot product
    return v * (1.0 / length); // divides the vector by its length
}

// box has min corner, max corner, and RGB color
struct Box {
    Vec min, max, color;
};

Box objects[] = { // Creates the objects in the scene
    // Main gray body of terminal
    {{-2, -0.5, -1.5}, {2, 0.5, 1.5}, {0.30, 0.33, 0.32}},

    // Green screen (in front of body)
    {{-1.6, -0.61, -0.2}, {1.6, -0.51, 1.1}, {0.03, 0.90, 0.12}},
};

const int COUNT = sizeof(objects) / sizeof(objects[0]); //counts number of boxes automatically

// checks if a ray intersects a box
// distance and normal are updated when an intersection occurs
bool intersect(Vec origin, Vec direction, Box box, double &distance, Vec &normal) {
    double nearT = -1e30; // starts with a very small entry distance
    double farT = 1e30; // starts with a very large exit distance
    Vec nearNormal = {0,0,0}; // stores the normal of the closest entry face

    for (int axis = 0; axis < 3; axis++) { // checks all three coordinate axes
        double o = axis == 0 ? origin.x: axis == 1 ? origin.y : origin.z; // gets ray origin coordinate for current axis

        double d = axis == 0 ? direction.x: axis == 1 ? direction.y: direction.z; // gets ray direction for current axis

        double low = axis == 0 ? box.min.x : axis == 1 ? box.min.y : box.min.z; // gets box's minimum boundary on this axis

        double high = axis == 0 ? box.max.x : axis == 1 ? box.max.y : box.max.z; // gets the box's maximum boundary on this axis

        if (fabs(d) < 0.000001) { // checks if ray is nearly parallel to this axis
            if (o < low || o > high) return false; // rejects a parallel ray outside the box's boundaries
            continue; // skips division by a nearly zero value
        }

        double t1 = (low-o)/d; // finds ray distance to minimum boundary
        double t2 = (high-o)/d; // finds ray distance to maximum boundary

        Vec n = {0,0,0}; // creates a temporary surface normal
        if (axis == 0) n.x = -1; // sets the initial normal for the X face
        if (axis == 1) n.y = -1; // sets the initial normal for the Y face
        if (axis == 2) n.z = -1; // sets the initial normal for the Z face

        if (t1 > t2) { // checks if the intersection distances are reversed
            swap(t1,t2); // puts the closer intersection first
            n = n * -1; // reverses the normal to match the entry face
        }

        if (t1 > nearT) { // checks whether this is the latest entry boundary
            nearT = t1; // updates the entry distance
            nearNormal = n; // saves the matching surface normal
        }

        farT = min(farT, t2); // keeps the earliest exit distance
        if (nearT > farT) return false; // rejects the ray if entry occurs after exit
    }
    // rejects hits behind or too close to the ray origin
    // this verion assumes the camera starts outside the boxes
    if (nearT <= 0.0001) return false;

    distance = nearT; // stores the calculated hit distance
    normal = nearNormal; // stores the surface normal at the hit
    return true; // reports a successful intersection
}

int main() { // program starts here
    ofstream image("terminal_ray.ppm"); // creates the output image file
    if (!image) { // checks whether the file opened correctly
        cerr << "Could not create output file.\n"; // prints an error if the file cannot be created
        return 1; // ends program with an error status
    }

    image << "P3\n" << WIDTH << " " << HEIGHT << "\n255\n"; // writes PPM image header and dimensions

    // Camera looking toward terminal
    Vec camera = {4,-8,3}; // positions camera in 3D space
    Vec forward = normalize(Vec{0,0,0} - camera); // calculates the direction from the camera toward the origin
    Vec right = normalize(cross(forward, {0,0,1})); // calculates the camera's horizontal direction
    Vec up = cross(right, forward);  // calculates the camera's vertical direction

    Vec light = normalize({-0.5, -1, 1}); // creates a normalized directional light vector

    // casting one ray through each pixel
    for (int y = 0; y < HEIGHT; y++) { // loops through each image row
        for (int x = 0; x < WIDTH; x++) { // loops through each pixel in the row
            double u = (2.0*x/WIDTH-1.0)*1.5; // calculates the horizontal camera-plane position
            double v = (1.0-2.0*y/HEIGHT)*1.2;   // calculates the vertical camera-plane position

            Vec direction = normalize( // calculates a normalized ray direction for this pixel
                forward + right*u + up*v
            );

            double closest = 1e30; // starts with a very large closest-hit distance
            Vec color = {0.04, 0.06, 0.05}; // sets default background color

            // closest box hit
            for (int i = 0; i < COUNT; i++) { // checks every box in scene
                double t; // stores the distance possible to hit
                Vec normal; // stores the normal of a possible hit

                // accepts an intersection only if it is closer
                if (intersect(camera,direction,objects[i],t,normal) && t < closest) {
                    closest = t; // updates closest hit distance

                    // Simple diffuse lighting
                    double brightness = max(0.0,dot(normal,light)); // calculates how directly the surface faces the light
                    brightness = 0.25 + 0.75*brightness; // adds ambient brightness and scales diffuse lighting

                    color = objects[i].color * brightness; // applys lighting to the object's RBG color
                }
            }

            // Convert RBG values to 0-255
            int r = int(min(1.0,color.x)*255); // converts red value to 0-255 range
            int g = int(min(1.0,color.y)*255); // converts green value to 0-255 range
            int b = int(min(1.0,color.z)*255); // converts blue value to 0-255 range

            image << r << " " << g << " " << b << "\n"; // writes the pixel's RBG values into the PPM file
        }
    }

    image.close(); // closes finished image file
    cout << "Created terminal_ray.ppm\n"; // prints confirmation that the image was created
    return 0; // ends program successfully
}