#include "Common/Model.h"
#include <cctype>
#include <cstring>
#include <map>
#include <sstream>
#include <stdexcept>

using std::string;

// يضمّن ملف assets.rc الموارد في البرنامج. لا نحتاج مسارًا على جهاز العرض.
static string resource(string name) {
    for (char& ch : name)
        ch = ch == '.' ? '_' : char(std::toupper((unsigned char)ch));
    HRSRC id = FindResourceA(nullptr, name.c_str(), MAKEINTRESOURCEA(10));
    if (!id) throw std::runtime_error("Missing resource: " + name);
    auto data = LockResource(LoadResource(nullptr, id));
    if (!data) throw std::runtime_error("Cannot read " + name);
    return string(static_cast<const char*>(data), SizeofResource(nullptr, id));
}

// جميع خامات الحي BMP غير مضغوطة بأبعاد 512 في 512، مرتبة من الأسفل.
static GLuint loadTexture(const string& file) {
    static std::map<string, GLuint> textures;
    if (textures.count(file)) return textures.at(file);
    string bmp = resource(file);
    if (bmp.size() < 54) throw std::runtime_error(file);
    BITMAPFILEHEADER header;
    BITMAPINFOHEADER info;
    std::memcpy(&header, bmp.data(), sizeof(header));
    std::memcpy(&info, bmp.data() + sizeof(header), sizeof(info));
    if (header.bfType != 0x4D42 || info.biBitCount != 24 || info.biCompression != BI_RGB ||
        info.biWidth != 512 || info.biHeight != 512 || header.bfOffBits > bmp.size() - 54 ||
        bmp.size() - header.bfOffBits < 512 * 512 * 3)
        throw std::runtime_error("Unexpected bitmap format: " + file);

    char* pixels = bmp.data() + header.bfOffBits;
    for (int i = 0; i < 512 * 512 * 3; i += 3)
        std::swap(pixels[i], pixels[i + 2]); // BGR إلى RGB
    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    if (gluBuild2DMipmaps(GL_TEXTURE_2D, 3, 512, 512, GL_RGB, GL_UNSIGNED_BYTE, pixels))
        throw std::runtime_error("Cannot load texture: " + file);
    textures[file] = texture;
    return texture;
}

static std::map<string, Surface> readMaterials(const string& file) {
    std::map<string, Surface> materials;
    std::istringstream input(resource(file));
    string line, key, name, path;
    while (std::getline(input, line)) {
        std::istringstream row(line);
        if (!(row >> key)) continue;
        if (key == "newmtl") row >> name;
        if (key == "Kd") {
            Point3& c = materials[name].color;
            row >> c.x >> c.y >> c.z;
            // قيم Blender خطية. نقرّبها إلى ألوان الشاشة.
            c = {sqrtf(c.x), sqrtf(c.y), sqrtf(c.z)};
        }
        if (key == "map_Kd") {
            row >> path;
            materials[name].texture = loadTexture(path.substr(path.find_last_of('/') + 1));
        }
    }
    return materials;
}

// صيغة ConchCourt تستخدم مثلثات، وكل رأس يشير إلى موضع وخامة واتجاه عمودي.
void loadModel(Model& model, const char* name) {
    auto materials = readMaterials(string(name) + ".mtl");
    std::istringstream input(resource(string(name) + ".obj"));
    std::vector<Point3> points(1), normals(1), uv(1); // الترقيم يبدأ من 1
    string line, key, object, material;
    auto* part = &model.fixed;
    while (std::getline(input, line)) {
        std::istringstream row(line);
        if (!(row >> key)) continue;
        if (key == "o") {
            row >> object;
            part = &model.fixed;
            if (object == "Door") part = &model.moving;
            if (object == "Left_Glass" || object == "Right_Glass") part = &model.glass;
        } else if (key == "usemtl") {
            row >> material;
        } else if (key == "v" || key == "vt" || key == "vn") {
            Point3 p = {};
            row >> p.x >> p.y;
            if (key != "vt") row >> p.z;
            if (key == "v") points.push_back(p);
            if (key == "vt") uv.push_back(p);
            if (key == "vn") normals.push_back(p);
        } else if (key == "f") {
            Triangle face;
            face.surface = materials.at(material);
            for (Corner& corner : face.corners) {
                int p, t, n;
                char a, b;
                if (!(row >> p >> a >> t >> b >> n) || a != '/' || b != '/')
                    throw std::runtime_error("Bad triangle in " + string(name));
                corner = {points.at(p), normals.at(n), uv.at(t).x, uv.at(t).y};
            }
            part->push_back(face);
        }
    }
}

void drawMesh(const std::vector<Triangle>& mesh, float alpha) {
    GLuint current = 0;
    glDisable(GL_TEXTURE_2D);
    glBegin(GL_TRIANGLES);
    for (const Triangle& face : mesh) {
        if (current != face.surface.texture) {
            glEnd();
            current = face.surface.texture;
            if (current) {
                glEnable(GL_TEXTURE_2D);
                glBindTexture(GL_TEXTURE_2D, current);
            } else glDisable(GL_TEXTURE_2D);
            glBegin(GL_TRIANGLES);
        }
        Point3 c = face.surface.color;
        glColor4f(c.x, c.y, c.z, alpha);
        for (const Corner& v : face.corners) {
            glNormal3f(v.normal.x, v.normal.y, v.normal.z);
            glTexCoord2f(v.u, v.v);
            glVertex3f(v.position.x, v.position.y, v.position.z);
        }
    }
    glEnd();
    glDisable(GL_TEXTURE_2D);
}
