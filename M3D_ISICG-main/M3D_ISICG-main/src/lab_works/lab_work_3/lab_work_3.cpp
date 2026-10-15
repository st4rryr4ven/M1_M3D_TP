#include "lab_work_3.hpp"
#include "imgui.h"
#include "utils/read_file.hpp"
#include "utils/random.hpp"
#include <iostream>
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "common/camera.hpp"

namespace M3D_ISICG
{
	const std::string LabWork3::_shaderFolder = "src/lab_works/lab_work_3/shaders/";

	LabWork3::~LabWork3()
	{
		if ( _cube.vao != GL_INVALID_INDEX )
		{
			glDisableVertexArrayAttrib( _cube.vao, 0 );
			glDeleteVertexArrays( 1, &_cube.vao );
		}
		if ( _cube.vboPositions != GL_INVALID_INDEX )
			glDeleteBuffers( 1, &_cube.vboPositions );
		if ( _cube.vboColor != GL_INVALID_INDEX )
			glDeleteBuffers( 1, &_cube.vboColor );
		if ( _cube.ebo != GL_INVALID_INDEX )
			glDeleteBuffers( 1, &_cube.ebo );
		if ( program != GL_INVALID_INDEX )
			glDeleteProgram( program );
	}

	bool LabWork3::init()
	{
		std::cout << "Initializing lab work 3..." << std::endl;
		glClearColor( _bgColor.x, _bgColor.y, _bgColor.z, _bgColor.w );

		// ===== Shaders =====
		const std::string vertexShaderStr	= readFile( _shaderFolder + "lw3.vert" );
		const std::string fragmentShaderStr = readFile( _shaderFolder + "lw3.frag" );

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

		_uModelMatrixLoc = glGetUniformLocation( program, "uModelMatrix" );
		_uViewMatrixLoc = glGetUniformLocation( program, "uViewMatrix" );
		_uProjectionMatrixLoc = glGetUniformLocation( program, "uProjectionMatrix" );

		glEnable( GL_DEPTH_TEST );

		_createCube();
		_initBuffers();
		_initCamera();

		glUseProgram( program );

		std::cout << "Done!" << std::endl;
		return true;
	}

	void LabWork3::animate( const float p_deltaTime )
{
	_cube.transformationMatrix = glm::rotate( _cube.transformationMatrix, p_deltaTime, Vec3f( 0.f, 1.f, 1.f ) );
	glProgramUniformMatrix4fv( program, _uModelMatrixLoc, 1, GL_FALSE,
	                           glm::value_ptr( _cube.transformationMatrix ) );
}

	void LabWork3::render()
	{
		glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
		glBindVertexArray( _cube.vao );
		glDrawElements( GL_TRIANGLES, _cube.indices.size(), GL_UNSIGNED_INT, 0 );
		glBindVertexArray( 0 );
	}

	void LabWork3::handleEvents( const SDL_Event & p_event )
{
	if ( p_event.type == SDL_KEYDOWN )
	{
		switch ( p_event.key.keysym.scancode )
		{
		case SDL_SCANCODE_W: // Front
			_camera.moveFront( _cameraSpeed );
			_updateViewMatrix(_camera.getViewMatrix());
			break;
		case SDL_SCANCODE_S: // Back
			_camera.moveFront( -_cameraSpeed );
			_updateViewMatrix(_camera.getViewMatrix());
			break;
		case SDL_SCANCODE_A: // Left
			_camera.moveRight( -_cameraSpeed );
			_updateViewMatrix(_camera.getViewMatrix());
			break;
		case SDL_SCANCODE_D: // Right
			_camera.moveRight( _cameraSpeed );
			_updateViewMatrix(_camera.getViewMatrix());
			break;
		case SDL_SCANCODE_R: // Up
			_camera.moveUp( _cameraSpeed );
			_updateViewMatrix(_camera.getViewMatrix());
			break;
		case SDL_SCANCODE_F: // Bottom
			_camera.moveUp( -_cameraSpeed );
			_updateViewMatrix(_camera.getViewMatrix());
			break;
		default: break;
		}
	}

	// Rotate when left click + motion (if not on Imgui widget).
	if ( p_event.type == SDL_MOUSEMOTION && p_event.motion.state & SDL_BUTTON_LMASK
		 && !ImGui::GetIO().WantCaptureMouse )
	{
		_camera.rotate( p_event.motion.xrel * _cameraSensitivity, p_event.motion.yrel * _cameraSensitivity );
		_updateViewMatrix(_camera.getViewMatrix());
	}
}

	void LabWork3::displayUI()
	{
		ImGui::Begin( "Settings lab work 3" );
		if(ImGui::SliderFloat("Fovy", &_cameraFovy, 1.f, 179.f)){
			_camera.setFovy(_cameraFovy);
			_updateProjectionMatrix(_camera.getProjectionMatrix());
		}
		ImGui::End();
	}

	void LabWork3::_createCube(){
		_cube.positions = {
			Vec3f(-0.5f, -0.5f, -0.5f), Vec3f(0.5f, -0.5f, -0.5f), Vec3f(0.5f, 0.5f, -0.5f), Vec3f(-0.5f, 0.5f, -0.5f),
			Vec3f(-0.5f, -0.5f, 0.5f), Vec3f(0.5f, -0.5f, 0.5f), Vec3f(0.5f, 0.5f, 0.5f), Vec3f(-0.5f, 0.5f, 0.5f)
		};
		_cube.colors = { getRandomVec3f(), getRandomVec3f(), getRandomVec3f(), getRandomVec3f(), 
						getRandomVec3f(), getRandomVec3f(), getRandomVec3f(), getRandomVec3f() };
		

		_cube.indices = {
			0, 1, 2,  0, 2, 3, // face arrière  
			4, 5, 6,  4, 6, 7, // face avant    
			0, 1, 5,  0, 5, 4, // face bas
			3, 2, 6,  3, 6, 7, // face haut
			0, 3, 7,  0, 7, 4, // face gauche
			1, 2, 6,  1, 6, 5  // face droite
		};

		_cube.transformationMatrix = glm::scale( Mat4f( 1.f ), Vec3f( 0.8f ) );
		glProgramUniformMatrix4fv( program, _uModelMatrixLoc, 1, GL_FALSE,
                           glm::value_ptr( _cube.transformationMatrix ) );


	}

	void LabWork3::_updateViewMatrix( const Mat4f & p_viewMatrix ){
		glProgramUniformMatrix4fv( program, _uViewMatrixLoc, 1, GL_FALSE, glm::value_ptr( p_viewMatrix ) );
	}

	void LabWork3::_updateProjectionMatrix( const Mat4f & p_projectionMatrix ){
		glProgramUniformMatrix4fv( program, _uProjectionMatrixLoc, 1, GL_FALSE, glm::value_ptr( p_projectionMatrix ) );
	}

	void LabWork3::_initBuffers(){
		// ===== VBO =====
		glCreateBuffers( 1, &_cube.vboPositions );
		glNamedBufferData( _cube.vboPositions, _cube.positions.size() * sizeof( Vec3f ), _cube.positions.data(), GL_STATIC_DRAW );

		glCreateBuffers( 1, &_cube.vboColor );
		glNamedBufferData( _cube.vboColor, _cube.colors.size() * sizeof( Vec3f ), _cube.colors.data(), GL_STATIC_DRAW );

		// ===== VAO =====
		glCreateVertexArrays( 1, &_cube.vao );
		glEnableVertexArrayAttrib( _cube.vao, 0 );
		glVertexArrayAttribFormat( _cube.vao, 0, 3, GL_FLOAT, GL_FALSE, 0 );
		glVertexArrayVertexBuffer( _cube.vao, 0, _cube.vboPositions, 0, sizeof( Vec3f ) );
		glVertexArrayAttribBinding( _cube.vao, 0, 0 );

		glEnableVertexArrayAttrib( _cube.vao, 1);
		glVertexArrayAttribFormat( _cube.vao, 1, 3, GL_FLOAT, GL_FALSE, 0 );
		glVertexArrayVertexBuffer( _cube.vao, 1, _cube.vboColor, 0, sizeof( Vec3f ) );
		glVertexArrayAttribBinding( _cube.vao, 1, 1 );

		// ===== EBO =====
		glCreateBuffers( 1, &_cube.ebo );
		glNamedBufferData( _cube.ebo, _cube.indices.size() * sizeof( GLuint ), _cube.indices.data(), GL_STATIC_DRAW );
		glVertexArrayElementBuffer( _cube.vao, _cube.ebo );
	}

	void LabWork3::_initCamera(){
		Camera camera;
		camera.setPosition( Vec3f( 0.f, 1.f, 3.f ) );
		camera.setScreenSize( getWindowWidth(), getWindowHeight() );
		camera.print();
		_updateViewMatrix( camera.getViewMatrix() );
		_updateProjectionMatrix( camera.getProjectionMatrix() );
	}

} // namespace M3D_ISICG
