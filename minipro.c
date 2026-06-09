#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 60
#define HEIGHT 20
#define MAX_OBJECTS 100

typedef enum {
    LINE,
    RECTANGLE,
    CIRCLE,
    TRIANGLE
} ShapeType;

typedef struct {
    int x1, y1, x2, y2;
} LineParams;

typedef struct {
    int x, y, w, h;
} RectParams;

typedef struct {
    int cx, cy, r;
} CircleParams;

typedef struct {
    int x1, y1, x2, y2, x3, y3;
} TriangleParams;

typedef struct {
    ShapeType type;
    union {
        LineParams line;
        RectParams rect;
        CircleParams circle;
        TriangleParams triangle;
    } data;
} Object;

// State variables
char canvas[HEIGHT][WIDTH];
Object objects[MAX_OBJECTS];
int object_count = 0;

// Function declarations
void clear_canvas();
void display_canvas();
void redraw_canvas();
void plot_pixel(int x, int y);
void draw_line(int x1, int y1, int x2, int y2);
void draw_rectangle(int x, int y, int w, int h);
void draw_circle(int cx, int cy, int r);
void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3);

int get_int_input(const char* prompt, int min_val, int max_val);
void add_object_menu();
void add_line();
void add_rectangle();
void add_circle();
void add_triangle();
void list_objects();
void delete_object_menu();

int main() {
    clear_canvas();
    int choice;

    while (1) {
        printf("\n============================================\n");
        printf("            2D GRAPHICS EDITOR\n");
        printf("============================================\n");
        printf("1. Add an Object\n");
        printf("2. Delete an Object\n");
        printf("3. Display the Canvas\n");
        printf("4. List All Objects\n");
        printf("5. Clear Canvas (Delete All)\n");
        printf("6. Exit\n");
        printf("============================================\n");

        choice = get_int_input("Enter your choice (1-6): ", 1, 6);

        switch (choice) {
            case 1:
                add_object_menu();
                redraw_canvas();
                break;
            case 2:
                delete_object_menu();
                redraw_canvas();
                break;
            case 3:
                redraw_canvas();
                display_canvas();
                break;
            case 4:
                list_objects();
                break;
            case 5:
                object_count = 0;
                redraw_canvas();
                printf("Canvas cleared!\n");
                break;
            case 6:
                printf("Exiting 2D Graphics Editor. Goodbye!\n");
                return 0;
        }
    }
}

// Clears the canvas buffer by setting all cells to '_'
void clear_canvas() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = '_';
        }
    }
}

// Displays the canvas on screen along with index helpers
void display_canvas() {
    printf("\n");
    // Column header tens digit
    printf("   ");
    for (int x = 0; x < WIDTH; x++) {
        if (x % 10 == 0) {
            printf("%d", x / 10);
        } else {
            printf(" ");
        }
    }
    printf("\n");
    
    // Column header units digit
    printf("   ");
    for (int x = 0; x < WIDTH; x++) {
        printf("%d", x % 10);
    }
    printf("\n");

    // Top border line
    printf("  +");
    for (int x = 0; x < WIDTH; x++) {
        printf("-");
    }
    printf("+\n");

    // Canvas rows
    for (int y = 0; y < HEIGHT; y++) {
        printf("%2d|", y);
        for (int x = 0; x < WIDTH; x++) {
            putchar(canvas[y][x]);
        }
        printf("|\n");
    }

    // Bottom border line
    printf("  +");
    for (int x = 0; x < WIDTH; x++) {
        printf("-");
    }
    printf("+\n\n");
}

// Clears canvas and redraws all objects in sequence
void redraw_canvas() {
    clear_canvas();
    for (int i = 0; i < object_count; i++) {
        Object obj = objects[i];
        switch (obj.type) {
            case LINE:
                draw_line(obj.data.line.x1, obj.data.line.y1, obj.data.line.x2, obj.data.line.y2);
                break;
            case RECTANGLE:
                draw_rectangle(obj.data.rect.x, obj.data.rect.y, obj.data.rect.w, obj.data.rect.h);
                break;
            case CIRCLE:
                draw_circle(obj.data.circle.cx, obj.data.circle.cy, obj.data.circle.r);
                break;
            case TRIANGLE:
                draw_triangle(obj.data.triangle.x1, obj.data.triangle.y1,
                              obj.data.triangle.x2, obj.data.triangle.y2,
                              obj.data.triangle.x3, obj.data.triangle.y3);
                break;
        }
    }
}

// Plots a single pixel on the canvas if within bounds
void plot_pixel(int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = '*';
    }
}

// Bresenham's Line Algorithm
void draw_line(int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = -abs(y2 - y1);
    int sx = x1 < x2 ? 1 : -1;
    int sy = y1 < y2 ? 1 : -1;
    int err = dx + dy;

    while (1) {
        plot_pixel(x1, y1);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            x1 += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y1 += sy;
        }
    }
}

// Draws borders of a rectangle
void draw_rectangle(int x, int y, int w, int h) {
    if (w <= 0 || h <= 0) return;
    draw_line(x, y, x + w - 1, y);
    draw_line(x + w - 1, y, x + w - 1, y + h - 1);
    draw_line(x + w - 1, y + h - 1, x, y + h - 1);
    draw_line(x, y + h - 1, x, y);
}

// Bresenham's Midpoint Circle Algorithm
void draw_circle(int cx, int cy, int r) {
    if (r < 0) return;
    int x = 0;
    int y = r;
    int d = 3 - 2 * r;

    // Initial 8-way symmetric plotting
    plot_pixel(cx + x, cy + y);
    plot_pixel(cx - x, cy + y);
    plot_pixel(cx + x, cy - y);
    plot_pixel(cx - x, cy - y);
    plot_pixel(cx + y, cy + x);
    plot_pixel(cx - y, cy + x);
    plot_pixel(cx + y, cy - x);
    plot_pixel(cx - y, cy - x);

    while (y >= x) {
        x++;
        if (d > 0) {
            y--;
            d = d + 4 * (x - y) + 10;
        } else {
            d = d + 4 * x + 6;
        }
        plot_pixel(cx + x, cy + y);
        plot_pixel(cx - x, cy + y);
        plot_pixel(cx + x, cy - y);
        plot_pixel(cx - x, cy - y);
        plot_pixel(cx + y, cy + x);
        plot_pixel(cx - y, cy + x);
        plot_pixel(cx + y, cy - x);
        plot_pixel(cx - y, cy - x);
    }
}

// Draws a triangle by connecting three vertices
void draw_triangle(int x1, int y1, int x2, int y2, int x3, int y3) {
    draw_line(x1, y1, x2, y2);
    draw_line(x2, y2, x3, y3);
    draw_line(x3, y3, x1, y1);
}

// Robust integer input parser with bounds validation
int get_int_input(const char* prompt, int min_val, int max_val) {
    int value;
    char buffer[100];
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            continue;
        }
        if (sscanf(buffer, "%d", &value) != 1) {
            printf("Invalid input. Please enter an integer.\n");
            continue;
        }
        if (value < min_val || value > max_val) {
            printf("Input out of range. Please enter a value between %d and %d.\n", min_val, max_val);
            continue;
        }
        return value;
    }
}

// Submenu to add an object
void add_object_menu() {
    printf("\n--- Choose Object Type ---\n");
    printf("1. Line\n");
    printf("2. Rectangle\n");
    printf("3. Circle\n");
    printf("4. Triangle\n");
    printf("5. Back to Main Menu\n");
    
    int choice = get_int_input("Enter choice (1-5): ", 1, 5);
    switch (choice) {
        case 1: add_line(); break;
        case 2: add_rectangle(); break;
        case 3: add_circle(); break;
        case 4: add_triangle(); break;
        case 5: return;
    }
}

void add_line() {
    if (object_count >= MAX_OBJECTS) {
        printf("Error: Maximum number of objects reached!\n");
        return;
    }
    printf("\n--- Add Line ---\n");
    int x1 = get_int_input("Enter start X (0-59): ", 0, WIDTH - 1);
    int y1 = get_int_input("Enter start Y (0-19): ", 0, HEIGHT - 1);
    int x2 = get_int_input("Enter end X (0-59): ", 0, WIDTH - 1);
    int y2 = get_int_input("Enter end Y (0-19): ", 0, HEIGHT - 1);

    objects[object_count].type = LINE;
    objects[object_count].data.line.x1 = x1;
    objects[object_count].data.line.y1 = y1;
    objects[object_count].data.line.x2 = x2;
    objects[object_count].data.line.y2 = y2;
    object_count++;
    printf("Line added successfully!\n");
}

void add_rectangle() {
    if (object_count >= MAX_OBJECTS) {
        printf("Error: Maximum number of objects reached!\n");
        return;
    }
    printf("\n--- Add Rectangle ---\n");
    int x = get_int_input("Enter Top-Left X (0-59): ", 0, WIDTH - 1);
    int y = get_int_input("Enter Top-Left Y (0-19): ", 0, HEIGHT - 1);
    int w = get_int_input("Enter Width (1-60): ", 1, WIDTH);
    int h = get_int_input("Enter Height (1-20): ", 1, HEIGHT);

    objects[object_count].type = RECTANGLE;
    objects[object_count].data.rect.x = x;
    objects[object_count].data.rect.y = y;
    objects[object_count].data.rect.w = w;
    objects[object_count].data.rect.h = h;
    object_count++;
    printf("Rectangle added successfully!\n");
}

void add_circle() {
    if (object_count >= MAX_OBJECTS) {
        printf("Error: Maximum number of objects reached!\n");
        return;
    }
    printf("\n--- Add Circle ---\n");
    int cx = get_int_input("Enter Center X (0-59): ", 0, WIDTH - 1);
    int cy = get_int_input("Enter Center Y (0-19): ", 0, HEIGHT - 1);
    int r = get_int_input("Enter Radius (0-30): ", 0, 30);

    objects[object_count].type = CIRCLE;
    objects[object_count].data.circle.cx = cx;
    objects[object_count].data.circle.cy = cy;
    objects[object_count].data.circle.r = r;
    object_count++;
    printf("Circle added successfully!\n");
}

void add_triangle() {
    if (object_count >= MAX_OBJECTS) {
        printf("Error: Maximum number of objects reached!\n");
        return;
    }
    printf("\n--- Add Triangle ---\n");
    int x1 = get_int_input("Enter Vertex 1 X (0-59): ", 0, WIDTH - 1);
    int y1 = get_int_input("Enter Vertex 1 Y (0-19): ", 0, HEIGHT - 1);
    int x2 = get_int_input("Enter Vertex 2 X (0-59): ", 0, WIDTH - 1);
    int y2 = get_int_input("Enter Vertex 2 Y (0-19): ", 0, HEIGHT - 1);
    int x3 = get_int_input("Enter Vertex 3 X (0-59): ", 0, WIDTH - 1);
    int y3 = get_int_input("Enter Vertex 3 Y (0-19): ", 0, HEIGHT - 1);

    objects[object_count].type = TRIANGLE;
    objects[object_count].data.triangle.x1 = x1;
    objects[object_count].data.triangle.y1 = y1;
    objects[object_count].data.triangle.x2 = x2;
    objects[object_count].data.triangle.y2 = y2;
    objects[object_count].data.triangle.x3 = x3;
    objects[object_count].data.triangle.y3 = y3;
    object_count++;
    printf("Triangle added successfully!\n");
}

// Lists all currently active objects
void list_objects() {
    if (object_count == 0) {
        printf("\nNo objects in the picture.\n");
        return;
    }
    printf("\nObjects in the picture:\n");
    for (int i = 0; i < object_count; i++) {
        printf("[%d] ", i + 1);
        switch (objects[i].type) {
            case LINE:
                printf("Line: (%d, %d) to (%d, %d)\n",
                       objects[i].data.line.x1, objects[i].data.line.y1,
                       objects[i].data.line.x2, objects[i].data.line.y2);
                break;
            case RECTANGLE:
                printf("Rectangle: Top-Left (%d, %d), Width %d, Height %d\n",
                       objects[i].data.rect.x, objects[i].data.rect.y,
                       objects[i].data.rect.w, objects[i].data.rect.h);
                break;
            case CIRCLE:
                printf("Circle: Center (%d, %d), Radius %d\n",
                       objects[i].data.circle.cx, objects[i].data.circle.cy,
                       objects[i].data.circle.r);
                break;
            case TRIANGLE:
                printf("Triangle: Vertices (%d, %d), (%d, %d), (%d, %d)\n",
                       objects[i].data.triangle.x1, objects[i].data.triangle.y1,
                       objects[i].data.triangle.x2, objects[i].data.triangle.y2,
                       objects[i].data.triangle.x3, objects[i].data.triangle.y3);
                break;
        }
    }
}

// Submenu to delete an object
void delete_object_menu() {
    if (object_count == 0) {
        printf("\nNo objects to delete.\n");
        return;
    }
    list_objects();
    int choice = get_int_input("Enter the number of the object to delete (or 0 to cancel): ", 0, object_count);
    if (choice == 0) {
        printf("Deletion cancelled.\n");
        return;
    }
    
    int index = choice - 1;
    // Shift elements
    for (int i = index; i < object_count - 1; i++) {
        objects[i] = objects[i + 1];
    }
    object_count--;
    printf("Object deleted successfully!\n");
}
