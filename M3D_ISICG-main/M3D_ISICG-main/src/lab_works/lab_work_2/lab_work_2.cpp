#include "lab_work_2.hpp"
#include "imgui.h"
#include "utils/read_file.hpp"
#include <iostream>

namespace M3D_ISICG
{
	const std::string LabWork2::_shaderFolder = "src/lab_works/lab_work_2/shaders/";

	LabWork2::~LabWork2()
	{
		if ( vao != GL_INVALID_INDEX )
		{
			glDisableVertexArrayAttrib( vao, 0 );
			glDeleteVertexArrays( 1, &vao );
		}
		if ( vbo != GL_INVALID_INDEX )
			glDeleteBuffers( 1, &vbo );
		if ( vboColor != GL_INVALID_INDEX )
			glDeleteBuffers( 1, &vboColor );
		if ( ebo != GL_INVALID_INDEX )
			glDeleteBuffers( 1, &ebo );
		if ( program != GL_INVALID_INDEX )
			glDeleteProgram( program );
	}

	bool LabWork2::init()
	{
		std::cout << "Initializing lab work 2..." << std::endl;
		glClearColor( _bgColor.x, _bgColor.y, _bgColor.z, _bgColor.w );

		// ===== Shaders =====
		const std::string vertexShaderStr	= readFile( _shaderFolder + "lw2.vert" );
		const std::string fragmentShaderStr = readFile( _shaderFolder + "lw2.frag" );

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

		uTranslationXLoc = glGetUniformLocation( program, "uTranslationX" );
		brightnessLoc = glGetUniformLocation( program, "brightness" );

		// ===== Données CPU =====
		positionTriangle = { Vec2f( -0.5f, 0.5f ), Vec2f( 0.5f, 0.5f ),
						 Vec2f( 0.5f, -0.5f ), Vec2f( -0.5f, -0.5f ) };

		indicesSommets = { 0, 1, 2, 0, 2, 3 };

		colorSommets = { { 1.0f, 0.0f, 0.0f, 1.0f },
						{ 0.0f, 1.0f, 0.0f, 1.0f },
						{ 0.0f, 0.0f, 1.0f, 1.0f },
						{ 1.0f, 0.0f, 1.0f, 1.0f } };

		// ===== VBO =====
		glCreateBuffers( 1, &vbo );
		glNamedBufferData( vbo, positionTriangle.size() * sizeof( Vec2f ), positionTriangle.data(), GL_STATIC_DRAW );

		glCreateBuffers( 1, &vboColor );
		glNamedBufferData( vboColor, colorSommets.size() * sizeof( Vec4f ), colorSommets.data(), GL_STATIC_DRAW );

		// ===== VAO =====
		glCreateVertexArrays( 1, &vao );
		glEnableVertexArrayAttrib( vao, 0 );
		glVertexArrayAttribFormat( vao, 0, 2, GL_FLOAT, GL_FALSE, 0 );
		glVertexArrayVertexBuffer( vao, 0, vbo, 0, sizeof( Vec2f ) );
		glVertexArrayAttribBinding( vao, 0, 0 );

		glEnableVertexArrayAttrib( vao, 1);
		glVertexArrayAttribFormat( vao, 1, 4, GL_FLOAT, GL_FALSE, 0 );
		glVertexArrayVertexBuffer( vao, 1, vboColor, 0, sizeof( Vec4f ) );
		glVertexArrayAttribBinding( vao, 1, 1 );

		// ===== EBO =====
		glCreateBuffers( 1, &ebo );
		glNamedBufferData( ebo, indicesSommets.size() * sizeof( Vec2f ), indicesSommets.data(), GL_STATIC_DRAW );
		glVertexArrayElementBuffer( vao, ebo );

		glUseProgram( program );

		std::cout << "Done!" << std::endl;
		return true;
	}

	void LabWork2::animate( const float p_deltaTime ) {
	glProgramUniform1f( program, uTranslationXLoc, static_cast<float>( glm::sin( _time ) ) * 0.5f );
	_time += p_deltaTime;
	}

	void LabWork2::render()
	{
		glClear( GL_COLOR_BUFFER_BIT );
		glBindVertexArray( vao );
		glDrawElements( GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0 );
		glBindVertexArray( 0 );
	}

	void LabWork2::handleEvents( const SDL_Event & p_event ) {}

	void LabWork2::displayUI()
	{
		ImGui::Begin( "Settings lab work 2" );
		//ImGui::Text( "No setting available!" );
		if (ImGui::SliderFloat( "Luminosité", &brightness, 0.0f, 1.0f )){
			glProgramUniform1f( program, brightnessLoc, brightness );	
		}

		if(ImGui::ColorEdit3( "Couleur de fond", &_bgColor.x )){
			glClearColor( _bgColor.x, _bgColor.y, _bgColor.z, _bgColor.w );
		}

		ImGui::End();
	}

} // namespace M3D_ISICG
