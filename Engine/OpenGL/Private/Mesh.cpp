#include <Mesh.h>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <Logs/Log.h>
#include <ThreadsManager.h>
#include <ResourceManager.h>
#include "../../../Library/tinyobjloader/tiny_obj_loader.h"

using namespace Bwt::Resources;

DEFINE_LOG_CATEGORY(LogMesh)
Bwt::Resources::Mesh::Mesh(Bwt::Core::ThreadPool& pool, const std::string& path)
{
    pool.EnqueueTask(&Mesh::LoadFromOBJ, this, path);
}
void Mesh::LoadFromOBJ(const std::filesystem::path& filepath)
{
    ZoneScoped;
    LOG(logDebug, LogMesh, "Loading file : ", filepath);
    status == Status::Loading;

    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;
    std::string warn, err;

    bool ret = tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, filepath.string().c_str());
    if (!warn.empty()) LOG(logWarning, LogMesh, warn);
    if (!err.empty())   LOG(logError, LogMesh, err);
    if (!ret) return;

    vertices.clear();
    indices.clear();
    std::unordered_map<int, uint32_t> vertexMap;

    for (const auto& shape : shapes)
    {
        for (const auto& index : shape.mesh.indices)
        {
            Vertex vert;

            // Positions
            vert.position.x = attrib.vertices[3 * index.vertex_index + 0];
            vert.position.y = attrib.vertices[3 * index.vertex_index + 1];
            vert.position.z = attrib.vertices[3 * index.vertex_index + 2];

            // Normales
            if (index.normal_index >= 0) {
                vert.normal.x = attrib.normals[3 * index.normal_index + 0];
                vert.normal.y = attrib.normals[3 * index.normal_index + 1];
                vert.normal.z = attrib.normals[3 * index.normal_index + 2];
            }
            else {
                vert.normal = Vector3{ 0.0f, 0.0f, 0.0f };
            }

            // UVs
            if (index.texcoord_index >= 0) {
                vert.textureUV.x = attrib.texcoords[2 * index.texcoord_index + 0];
                vert.textureUV.y = attrib.texcoords[2 * index.texcoord_index + 1];
            }
            else {
                vert.textureUV = Vector2{ 0.0f, 0.0f };
            }

            vertices.push_back(vert);
            indices.push_back(static_cast<uint32_t>(vertices.size() - 1));
        }
    }

    LOG(logInfo, LogMesh, "Loaded OBJ file: " + filepath.string() + " with " +
        std::to_string(vertices.size()) + " vertices.");
    status == Status::CPU_Only;
    ResourceManager::Instance()->PushUploadQueue(this);
    return;
}


void Bwt::Resources::Mesh::UploadGPU()
{
    ZoneScoped;
    glCreateVertexArrays(1, &VAO);
    glCreateBuffers(1, &VBO);
    glCreateBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float) * 8, vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int),
        indices.data(), GL_STATIC_DRAW);
    // vertex positions
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);
    // vertex normals
    
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(3 * (sizeof(float))));
    glEnableVertexAttribArray(1);
    // vertex texture coords
    
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(6 * (sizeof(float))));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
    status == Status::Finish;
}

void Bwt::Resources::Mesh::Draw()
{
    glBindVertexArray(VAO);
    glDrawElements(shapeType, indices.size(), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Bwt::Resources::Mesh::SetShapeType(ShapeType type)
{
    this->shapeType = type;
}

std::vector<float> Bwt::Resources::Mesh::GetVertexData()
{
    std::vector<float> data;
    for (int i = 0; i < vertices.size(); i+= 8)
    {
        data.push_back(vertices[i].position.x);
        data.push_back(vertices[i].position.y);
        data.push_back(vertices[i].position.z);

        data.push_back(vertices[i].normal.x);
        data.push_back(vertices[i].normal.y);
        data.push_back(vertices[i].normal.z);

        data.push_back(vertices[i].textureUV.x);
        data.push_back(vertices[i].textureUV.y);
    }
    return data;
}
