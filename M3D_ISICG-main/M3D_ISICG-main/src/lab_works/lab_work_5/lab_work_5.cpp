#include "lab_work_5.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "imgui.h"
#include "utils/read_file.hpp"
#include <iostream>

namespace M3D_ISICG
{
	const std::string LabWork5::_shaderFolder = "src/lab_works/lab_work_5/shaders/";

	LabWork5::~LabWork5()
	{
		if ( program != GL_INVALID_INDEX )
			glDeleteProgram( program );
	}

	bool LabWork5::init()
	{
		std::cout << "Initializing lab work 5..." << std::endl;
		glClearColor( _bgColor.x, _bgColor.y, _bgColor.z, _bgColor.w );
		glEnable( GL_DEPTH_TEST );

		// ===== Modèle =====
		_triangleMeshModel.load( "sponza", "src/lab_works/common/models/sponza/sponza.obj" );

		_modelMatrix = _triangleMeshModel._transformation;

		// ===== Shaders =====
		const std::string vertexShaderStr	= readFile( _shaderFolder + "lw5.vert" );
		const std::string fragmentShaderStr = readFile( _shaderFolder + "lw5.frag" );

		const GLuint vertexShader	= glCreateShader( GL_VERTEX_SHADER );
		const GLuint fragmentShader = glCreateShader( GL_FRAGMENT_SHADER );

		const GLchar * vSrc = vertexShaderStr.c_str();
		const GLchar * fSrc = fragmentShaderStr.c_str();

		glShaderSource( vertexShader, 1, &vSrc, NULL );
		glShaderSource( fragmentShader, 1, &fSrc, NULL );

		glCompileShader( vertexShader );
		glCompileShader( fragmentShader );

		GLint  compiled;
		GLchar log[ 1024 ];

		glGetShaderiv( vertexShader, GL_COMPILE_STATUS, &compiled );
		if ( !compiled )
		{
			glGetShaderInfoLog( vertexShader, sizeof( log ), NULL, log );
			glDeleteShader( vertexShader );
			glDeleteShader( fragmentShader );
			std::cerr << "Error compiling vertex shader: " << log << std::endl;
			return false;
		}

		glGetShaderiv( fragmentShader, GL_COMPILE_STATUS, &compiled );
		if ( !compiled )
		{
			glGetShaderInfoLog( fragmentShader, sizeof( log ), NULL, log );
			glDeleteShader( vertexShader );
			glDeleteShader( fragmentShader );
			std::cerr << "Error compiling fragment shader: " << log << std::endl;
			return false;
		}

		// ===== Programme =====
		program = glCreateProgram();
		glAttachShader( program, vertexShader );
		glAttachShader( program, fragmentShader );
		glLinkProgram( program );
		//glEnable(GL_BLEND);
		//glBlendFunc( GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA );

		GLint linked;
		glGetProgramiv( program, GL_LINK_STATUS, &linked );
		if ( !linked )
		{
			glGetProgramInfoLog( program, sizeof( log ), NULL, log );
			std::cerr << "Error linking program: " << log << std::endl;
			return false;
		}

		glDeleteShader( vertexShader );
		glDeleteShader( fragmentShader );

		_uMVPMatrixLoc    = glGetUniformLocation( program, "uMVPMatrix" );
		_uMVMatrixLoc     = glGetUniformLocation( program, "uMVMatrix" );
		_uNormalMatrixLoc = glGetUniformLocation( program, "uNormalMatrix" );
		_uLightPosLoc     = glGetUniformLocation( program, "uLightPos" );

		// ===== Caméra =====
		_camera.setPosition( Vec3f( 0.f, 0.f, 0.2f ) );
		_camera.setScreenSize( getWindowWidth(), getWindowHeight() );

		glUseProgram( program );

		std::cout << "Done!" << std::endl;
		return true;
	}

	void LabWork5::animate( const float p_deltaTime ) {}

	void LabWork5::render()
	{
		glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
	
		const Mat4f &view        = _camera.getViewMatrix();
		const Mat4f MV           = view * scale(_modelMatrix, glm::vec3(0.005f));
		const Mat4f MVP          = _camera.getProjectionMatrix() * MV;
		const Mat4f normalMatrix = glm::transpose( glm::inverse( MV ) );

		glProgramUniformMatrix4fv( program, _uMVMatrixLoc,     1, GL_FALSE, glm::value_ptr( MV ) );
		glProgramUniformMatrix4fv( program, _uMVPMatrixLoc,    1, GL_FALSE, glm::value_ptr( MVP ) );
		glProgramUniformMatrix4fv( program, _uNormalMatrixLoc, 1, GL_FALSE, glm::value_ptr( normalMatrix ) );

		const Vec3f lightPosView = Vec3f( 0.f, 0.f, 0.f ); // la caméra est l'origine en espace caméra
		glProgramUniform3fv( program, _uLightPosLoc, 1, glm::value_ptr( lightPosView ) );

		_triangleMeshModel.render( program );
	}

	void LabWork5::handleEvents( const SDL_Event & p_event )
	{
		if ( p_event.type == SDL_KEYDOWN )
		{
			switch ( p_event.key.keysym.scancode )
			{
			case SDL_SCANCODE_W: // Front
				_camera.moveFront( _cameraSpeed );
				break;
			case SDL_SCANCODE_S: // Back
				_camera.moveFront( -_cameraSpeed );
				break;
			case SDL_SCANCODE_A: // Left
				_camera.moveRight( -_cameraSpeed );
				break;
			case SDL_SCANCODE_D: // Right
				_camera.moveRight( _cameraSpeed );
				break;
			case SDL_SCANCODE_R: // Up
				_camera.moveUp( _cameraSpeed );
				break;
			case SDL_SCANCODE_F: // Bottom
				_camera.moveUp( -_cameraSpeed );
				break;
			default: break;
			}
		}

		// Rotate when left click + motion (if not on Imgui widget).
		if ( p_event.type == SDL_MOUSEMOTION && p_event.motion.state & SDL_BUTTON_LMASK
			&& !ImGui::GetIO().WantCaptureMouse )
		{
			_camera.rotate( p_event.motion.xrel * _cameraSensitivity, p_event.motion.yrel * _cameraSensitivity );
		}
	}

	void LabWork5::displayUI()
	{
		ImGui::Begin( "Settings lab work 5" );
		ImGui::Text( "No setting available!" );
		ImGui::End();
	}

	

} // namespace M3D_ISICG