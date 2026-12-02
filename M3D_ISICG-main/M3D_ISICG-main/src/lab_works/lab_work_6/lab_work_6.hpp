#ifndef __LAB_WORK_6_HPP__
#define __LAB_WORK_6_HPP__

#include "GL/gl3w.h"
#include "common/base_lab_work.hpp"
#include "common/camera.hpp"
#include "common/models/triangle_mesh_model.hpp"
#include "define.hpp"


namespace M3D_ISICG
{
	class LabWork6 : public BaseLabWork
	{
	  public:
		LabWork6() : BaseLabWork() {}
		~LabWork6();

		bool init() override;
		void animate( const float p_deltaTime ) override;
		void render() override;

		void handleEvents( const SDL_Event & p_event ) override;
		void displayUI() override;
		bool prepareGBuffer();
		bool initGeometryPassProgram();
		void geometryPass();
		bool initShadingPassProgram();
		void createQuad();
		void shadingPass();
		bool prepareGammaFbo();
		void gammaPass();
		bool initGammaPassProgram();

	  private:
		// ================ Scene data.
		TriangleMeshModel _triangleMeshModel;
		Mat4f			  _modelMatrix = Mat4f( 1.f );
		Camera			  _camera;
		GLint			  _uMVPMatrixLoc = -1;
		GLint             _uMVMatrixLoc     = -1;
		GLint             _uNormalMatrixLoc = -1;
		GLint 		      _uLightPos = -1;
		// ================

		// ================ GL data.
		GLuint _geometryPassProgram = GL_INVALID_INDEX;
		GLuint _shadingPassProgram 	= GL_INVALID_INDEX;
		GLuint _gammaPassProgram 	= GL_INVALID_INDEX;
		std::vector<Vec2f> positionTriangle;
		std::vector<GLuint> indicesSommets;
		GLuint vbo	       		= GL_INVALID_INDEX;
		GLuint vao	       		= GL_INVALID_INDEX;
		GLuint ebo	       		= GL_INVALID_INDEX;
		GLuint _fbo        		= 0;
		GLuint _fboGamma        = 0;
		GLuint _fboGammaTexture = 0;

		// ================

		// ================ Settings.
		Vec4f _bgColor			 = Vec4f( 0.8f, 0.8f, 0.8f, 1.f );
		float _cameraSpeed		 = 0.1f;
		float _cameraSensitivity = 0.1f;
		// ================


		// Donne un nom à chaque case du tableau (valeurs 0, 1, 2, ...).
		enum GBufferTexture
		{
			GB_POSITION = 0, 
			GB_NORMAL,		 
			GB_AMBIENT,		 
			GB_DIFFUSE,		 
			GB_SPECULAR,	 
			GB_DEPTH,		 
			GB_COUNT		 
		};

		// Identifiants OpenGL des six textures, initialisés à 0 (aucune texture).
		GLuint _gBufferTextures[ GB_COUNT ] = { 0 };

		static const std::string _shaderFolder;
	};
} // namespace M3D_ISICG

#endif // __LAB_WORK_6_HPP__
