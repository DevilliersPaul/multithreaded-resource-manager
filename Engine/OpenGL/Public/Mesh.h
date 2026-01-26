#pragma once
#include "Interface.h"
#include "CommonInclude.h"
#include <buffer.h>
#include <Textures.h>
#include <Logs/LogMacros.h>

DECLARE_LOG_CATEGORY_EXTERN(LogMesh)

namespace Bwt
{
    namespace Resources
    {
        struct Vertex
        {
            Vector3 position;
            Vector3 normal;
            Vector2 textureUV;

            bool operator==(const Vertex& other) const
            {
                return position.x == other.position.x &&
                    position.y == other.position.y &&
                    position.z == other.position.z &&
                    normal.x == other.normal.x &&
                    normal.y == other.normal.y &&
                    normal.z == other.normal.z &&
                    textureUV.x == other.textureUV.x &&
                    textureUV.y == other.textureUV.y;
            }
        };

        enum ShapeType
        {
            WIREFRAME = 0x0001,
            FILL = 0x0004,
        };

        class Mesh : public IResource
        {
        public:
            Mesh() = default;
            ~Mesh() = default;
            Mesh(Bwt::Core::ThreadPool& pool, const std::string& path);

            bool LoadFromOBJ(const std::filesystem::path& filepath);
            void CreateBufferForShader();
            void Draw();
            void SetShapeType(ShapeType type);

            std::vector<float> GetVertexData();

            const std::vector<Vertex>& GetVertices() const { return vertices; }
            const std::vector<uint32_t>& GetIndices() const { return indices; }

            unsigned int VBO = 0;
            unsigned int EBO = 0;
            unsigned int VAO = 0;

            unsigned int gSamplerLocation;
			ShapeType shapeType = ShapeType::FILL;
            Texture* pTexture = nullptr;

        private:
            std::vector<Vertex> vertices;
            std::vector<uint32_t> indices;
        };

    }
}