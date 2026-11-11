#include "lab_work_4.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "imgui.h"
#include "utils/read_file.hpp"
#include <iostream>

namespace M3D_ISICG
{
	const std::string LabWork4::_shaderFolder = "src/lab_works/lab_work_4/shaders/";

	LabWork4::~LabWork4()
	{
		if ( program != GL_INVALID_INDEX )
			glDeleteProgram( program );
	}

	bool LabWork4::init()
	{
		std::cout << "Initializing lab work 4..." << std::endl;
		glClearColor( _bgColor.x, _bgColor.y, _bgColor.z, _bgColor.w );
		glEnable( GL_DEPTH_TEST );

		// ===== Modèle =====
		_triangleMeshModel.load( "conference", "src/lab_works/common/models/conference.obj" );

		// ===== Shaders =====
		const std::string vertexShaderStr	= readFile( _shaderFolder + "lw4.vert" );
		const std::string fragmentShaderStr = readFile( _shaderFolder + "lw4.frag" );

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
		_modelMatrix      = glm::scale( Mat4f( 1.f ), Vec3f( 0.003f ) );
		_uLightPosLoc = glGetUniformLocation( program, "uLightPos" );

		// ===== Caméra =====
		_camera.setPosition( Vec3f( 0.f, 1.f, 3.f ) );
		_camera.setScreenSize( getWindowWidth(), getWindowHeight() );

		glUseProgram( program );

		std::cout << "Done!" << std::endl;
		return true;
	}

	void LabWork4::animate( const float p_deltaTime ) {}

	void LabWork4::render()
	{
		glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

		const Mat4f view         = _camera.getViewMatrix();
		const Mat4f MV           = view * _modelMatrix;
		const Mat4f MVP          = _camera.getProjectionMatrix() * MV;
		const Mat4f normalMatrix = glm::transpose( glm::inverse( MV ) );

		glProgramUniformMatrix4fv( program, _uMVMatrixLoc,     1, GL_FALSE, glm::value_ptr( MV ) );
		glProgramUniformMatrix4fv( program, _uMVPMatrixLoc,    1, GL_FALSE, glm::value_ptr( MVP ) );
		glProgramUniformMatrix4fv( program, _uNormalMatrixLoc, 1, GL_FALSE, glm::value_ptr( normalMatrix ) );

		const Vec3f lightPosView = Vec3f( view * Vec4f( _lightPos, 1.f ) );
		glProgramUniform3fv( program, _uLightPosLoc, 1, glm::value_ptr( lightPosView ) );

		_triangleMeshModel.render( program );
	}

	void LabWork4::handleEvents( const SDL_Event & p_event )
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

	void LabWork4::displayUI()
	{
		ImGui::Begin( "Settings lab work 4" );
		ImGui::Text( "No setting available!" );
		ImGui::End();
	}

	

} // namespace M3D_ISICG