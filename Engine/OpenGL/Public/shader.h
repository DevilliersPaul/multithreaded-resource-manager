#pragma once

#include <string>
#include <Matrix4.h>
#include <Color.h>
#include "Interface.h"
#include <Logs/LogMacros.h>
#include <future>

DECLARE_LOG_CATEGORY_EXTERN(LogShader)

namespace Bwt
{
	namespace Resources
	{
		class Shader : public IResource
		{
		public:
			Shader() = default;
			void LoadShaderVertFragShader(const char* vertexShaderFilePath, const char* fragmentShaderFilePath);
			void UploadGPU();
			~Shader();
			void UseShader() const;
			void SetUniformVector2(const char* name, Vector2 value);
			void SetUniformVector3(const char* name, Vector3 value);
			void SetUniformVector4(const char* name, float v0, float v1, float v2, float v3);
			void SetUniformVector4(const char* name, Vector4 value);
			void SetUniformFloat(const char* name, float value);
			void SetUniformMatrix3(const char* name, Matrix3 value);
			void SetUniformMatrix4(const char* name, Matrix4 value);
			void SetUniformColor(const char* name, Color value);
			void SetUniformInt(const char* name, int value);

		private:
			int m_shaderProgram;
			std::string vertexCode;
			std::string fragmentCode;

			std::string ExtractCode(const char* filePath);
			void Success(unsigned int shader);
			//int  ConfigureVertexShader(const char* vertexShaderSource);
			//int  ConfigureFragmentShader(const char* fragmentShaderSource);
			//void ConfigureShaderProgram(int vertexShaderIndex, int fragementShaderIndex);
		};
	}
}