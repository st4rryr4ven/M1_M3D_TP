#ifndef __LAB_WORK_3_HPP__
#define __LAB_WORK_3_HPP__

#include "GL/gl3w.h"
#include "common/base_lab_work.hpp"
#include "define.hpp"
#include <vector>
#include "common/camera.hpp"

namespace M3D_ISICG
{
	class LabWork3 : public BaseLabWork
	{
	  public:
		LabWork3() : BaseLabWork() {}
		~LabWork3();

		bool init() override;
		void animate( const float p_deltaTime ) override;
		void render() override;

		void handleEvents( const SDL_Event & p_event ) override;
		void displayUI() override;

		void _createCube();
		void _initBuffers( );
		void _initCamera();

		void _updateViewMatrix( const Mat4f & p_viewMatrix );
		void _updateProjectionMatrix( const Mat4f & p_projectionMatrix );

	  private:
		// ================ Scene data.
		struct Mesh{
			std::vector<Vec3f> positions;
			std::vector<Vec3f> colors;
			std::vector<GLuint> indices;
			Mat4f transformationMatrix = Mat4f(1.0f);
			GLuint vboPositions = GL_INVALID_INDEX;
			GLuint vboColor	    = GL_INVALID_INDEX;
			GLuint vao	        = GL_INVALID_INDEX;
			GLuint ebo	        = GL_INVALID_INDEX;
		};
		Mesh _cube;

		GLint _uModelMatrixLoc = -1;
		GLint _uViewMatrixLoc = -1;
		GLint _uProjectionMatrixLoc = -1;
		// ================

		// ================ GL data.
		GLuint program     = GL_INVALID_INDEX;
		// ================

		// ================ Settings.
		Vec4f _bgColor = Vec4f( 0.8f, 0.8f, 0.8f, 1.f ); // Background color
		// ================

		float _cameraSpeed		 = 0.1f;
		float _cameraSensitivity = 0.1f;
		float _cameraFovy		 = 60.f;
		Camera _camera;

		static const std::string _shaderFolder;

		
	};
} // namespace M3D_ISICG

#endif // __LAB_WORK_3_HPP__
