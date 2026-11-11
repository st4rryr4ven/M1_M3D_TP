#ifndef __LAB_WORK_4_HPP__
#define __LAB_WORK_4_HPP__

#include "GL/gl3w.h"
#include "common/base_lab_work.hpp"
#include "common/camera.hpp"
#include "common/models/triangle_mesh_model.hpp"
#include "define.hpp"


namespace M3D_ISICG
{
	class LabWork4 : public BaseLabWork
	{
	  public:
		LabWork4() : BaseLabWork() {}
		~LabWork4();

		bool init() override;
		void animate( const float p_deltaTime ) override;
		void render() override;

		void handleEvents( const SDL_Event & p_event ) override;
		void displayUI() override;

	  private:
		// ================ Scene data.
		TriangleMeshModel _triangleMeshModel;
		Mat4f			  _modelMatrix = Mat4f( 1.f );
		Camera			  _camera;
		GLint			  _uMVPMatrixLoc = -1;
		GLint             _uMVMatrixLoc     = -1;
		GLint             _uNormalMatrixLoc = -1;
		GLint             _uLightPosLoc = -1;
        Vec3f _lightPos     = Vec3f( 0.f, 2.f, 0.f ); 
		// ================

		// ================ GL data.
		GLuint program = GL_INVALID_INDEX;
		// ================

		// ================ Settings.
		Vec4f _bgColor			 = Vec4f( 0.8f, 0.8f, 0.8f, 1.f );
		float _cameraSpeed		 = 0.1f;
		float _cameraSensitivity = 0.1f;
		// ================

		static const std::string _shaderFolder;
	};
} // namespace M3D_ISICG

#endif // __LAB_WORK_4_HPP__
