#include "lab_work_6.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "imgui.h"
#include "utils/read_file.hpp"
#include <iostream>

namespace M3D_ISICG
{
	const std::string LabWork6::_shaderFolder = "src/lab_works/lab_work_6/shaders/";

	LabWork6::~LabWork6()
	{
		_triangleMeshModel.cleanGL();

		if ( vao != GL_INVALID_INDEX )
		{
			glDisableVertexArrayAttrib( vao, 0 );
			glDeleteVertexArrays( 1, &vao );
		}
		if ( vbo != GL_INVALID_INDEX )
			glDeleteBuffers( 1, &vbo );
	
		if ( ebo != GL_INVALID_INDEX )
			glDeleteBuffers( 1, &ebo );

		if ( _geometryPassProgram != GL_INVALID_INDEX )
			glDeleteProgram( _geometryPassProgram );

		if(_shadingPassProgram != GL_INVALID_INDEX)
			glDeleteProgram(_shadingPassProgram);

		if(_gammaPassProgram != GL_INVALID_INDEX)
			glDeleteProgram(_gammaPassProgram);
			
		glDeleteFramebuffers( 1, &_fbo );
		glDeleteFramebuffers( 1, &_fboGamma );
    	glDeleteTextures( GB_COUNT, _gBufferTextures );
		glDeleteTextures( 1, &_fboGammaTexture );
	}

	bool LabWork6::init()
	{
		std::cout << "Initializing lab work 6..." << std::endl;
		glClearColor( _bgColor.x, _bgColor.y, _bgColor.z, _bgColor.w );
		glEnable( GL_DEPTH_TEST );

		// ===== Modèle =====
		_triangleMeshModel.load( "sponza", "src/lab_works/common/models/sponza/sponza.obj" );
		_modelMatrix = _triangleMeshModel._transformation;

		if(!initGeometryPassProgram()){
			return false;
		}

		if(!initShadingPassProgram()){
			return false;
		}

		if(!initGammaPassProgram()){
			return false;
		}

		createQuad();

		if ( !prepareGBuffer() )
			return false;

		if( !prepareGammaFbo() )
			return false;

		// ===== Caméra =====
		_camera.setPosition( Vec3f( 0.f, 0.f, 0.2f ) );
		_camera.setScreenSize( getWindowWidth(), getWindowHeight() );
		
		std::cout << "Done!" << std::endl;
		return true;
	}

	void LabWork6::animate( const float p_deltaTime ) {}

	void LabWork6::render()
	{
		glEnable(GL_DEPTH_TEST);

		geometryPass();

		shadingPass();

		gammaPass();

		//pour tester la geometry pass
		//glNamedFramebufferReadBuffer( _fbo, GL_COLOR_ATTACHMENT3 ); // diffuse
		//glBlitNamedFramebuffer(_fbo, 0, 0, 0, _windowWidth, _windowHeight, 0, 0, _windowWidth, _windowHeight, GL_COLOR_BUFFER_BIT, GL_NEAREST );

	}

	void LabWork6::handleEvents( const SDL_Event & p_event )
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

	void LabWork6::displayUI()
	{
		ImGui::Begin( "Settings lab work 6" );
		ImGui::Text( "No setting available!" );
		ImGui::End();
	}

	bool LabWork6::prepareGBuffer()
    {
        glCreateFramebuffers( 1, &_fbo );
        for ( int i = 0; i < GB_COUNT; ++i )
        {
            glCreateTextures( GL_TEXTURE_2D, 1, &_gBufferTextures[ i ] );

            // Format selon le contenu
            const GLenum format = ( i == GB_DEPTH ) ? GL_DEPTH_COMPONENT32F : GL_RGBA32F;
            glTextureStorage2D( _gBufferTextures[ i ], 1, format, _windowWidth, _windowHeight );
            glTextureParameteri( _gBufferTextures[ i ], GL_TEXTURE_MIN_FILTER, GL_NEAREST );
            glTextureParameteri( _gBufferTextures[ i ], GL_TEXTURE_MAG_FILTER, GL_NEAREST );

            const GLenum attachment = ( i == GB_DEPTH ) ? GL_DEPTH_ATTACHMENT : GL_COLOR_ATTACHMENT0 + i;

            glNamedFramebufferTexture( _fbo, attachment, _gBufferTextures[ i ], 0 );
        }

        const GLenum drawBuffers[] = { GL_COLOR_ATTACHMENT0,
                                       GL_COLOR_ATTACHMENT1,
                                       GL_COLOR_ATTACHMENT2,
                                       GL_COLOR_ATTACHMENT3,
                                       GL_COLOR_ATTACHMENT4 };
        glNamedFramebufferDrawBuffers( _fbo, 5, drawBuffers );

        if ( glCheckNamedFramebufferStatus( _fbo, GL_DRAW_FRAMEBUFFER ) != GL_FRAMEBUFFER_COMPLETE )
        {
            std::cerr << "Erreur : FBO du G-Buffer incomplet" << std::endl;
            return false;
        }

        return true;
    }

	bool LabWork6::initGeometryPassProgram()
	{
		// ===== Shaders =====
		const std::string vertexShaderStr	= readFile( _shaderFolder + "geometry_pass.vert" );
		const std::string fragmentShaderStr = readFile( _shaderFolder + "geometry_pass.frag" );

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
		_geometryPassProgram = glCreateProgram();
		glAttachShader( _geometryPassProgram, vertexShader );
		glAttachShader( _geometryPassProgram, fragmentShader );
		glLinkProgram( _geometryPassProgram );
        
		GLint linked;
		glGetProgramiv( _geometryPassProgram, GL_LINK_STATUS, &linked );
		glDeleteShader( vertexShader );
		glDeleteShader( fragmentShader );
		
		if ( !linked )
		{
			glGetProgramInfoLog( _geometryPassProgram, sizeof( log ), NULL, log );
			std::cerr << "Error linking geometry pass program: " << log << std::endl;
			return false;
		}

		_uMVPMatrixLoc    = glGetUniformLocation( _geometryPassProgram, "uMVPMatrix" );
		_uMVMatrixLoc     = glGetUniformLocation( _geometryPassProgram, "uMVMatrix" );
		_uNormalMatrixLoc = glGetUniformLocation( _geometryPassProgram, "uNormalMatrix" );

		return true;
		
	}

	void LabWork6::geometryPass()
	{
		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, _fbo);
		glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
	
		const Mat4f &view        = _camera.getViewMatrix();
		const Mat4f MV           = view * scale(_modelMatrix, glm::vec3(0.005f));
		const Mat4f MVP          = _camera.getProjectionMatrix() * MV;
		const Mat4f normalMatrix = glm::transpose( glm::inverse( MV ) );

		glProgramUniformMatrix4fv( _geometryPassProgram, _uMVMatrixLoc,     1, GL_FALSE, glm::value_ptr( MV ) );
		glProgramUniformMatrix4fv( _geometryPassProgram, _uMVPMatrixLoc,    1, GL_FALSE, glm::value_ptr( MVP ) );
		glProgramUniformMatrix4fv( _geometryPassProgram, _uNormalMatrixLoc, 1, GL_FALSE, glm::value_ptr( normalMatrix ) );

		glUseProgram(_geometryPassProgram);

		_triangleMeshModel.render( _geometryPassProgram );

		glBindFramebuffer(GL_DRAW_FRAMEBUFFER,0);
	}

	bool LabWork6::initShadingPassProgram()
	{
		// ===== Shaders =====
		const std::string vertexShaderStr	= readFile( _shaderFolder + "shading_pass.vert" );
		const std::string fragmentShaderStr = readFile( _shaderFolder + "shading_pass.frag" );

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
		_shadingPassProgram = glCreateProgram();
		glAttachShader( _shadingPassProgram, vertexShader );
		glAttachShader( _shadingPassProgram, fragmentShader );
		glLinkProgram( _shadingPassProgram);
		
		
        
		GLint linked;
		glGetProgramiv( _shadingPassProgram, GL_LINK_STATUS, &linked );
		glDeleteShader( vertexShader );
		glDeleteShader( fragmentShader );
		
		if ( !linked )
		{
			glGetProgramInfoLog( _shadingPassProgram, sizeof( log ), NULL, log );
			std::cerr << "Error linking shading pass program: " << log << std::endl;
			return false;
		}

		_uLightPos = glGetUniformLocation( _shadingPassProgram, "uLightPos" );

		return true;
	}

	void LabWork6::createQuad()
	{
		positionTriangle = { Vec2f( -1.0f, 1.0f ), Vec2f( 1.0f, 1.0f ),
						 Vec2f( 1.0f, -1.0f ), Vec2f( -1.0f, -1.0f ) };

		indicesSommets = { 0, 1, 2, 0, 2, 3 };

		// ===== VBO =====
		glCreateBuffers( 1, &vbo );
		glNamedBufferData( vbo, positionTriangle.size() * sizeof( Vec2f ), positionTriangle.data(), GL_STATIC_DRAW );

		// ===== VAO =====
		glCreateVertexArrays( 1, &vao );
		glEnableVertexArrayAttrib( vao, 0 );
		glVertexArrayAttribFormat( vao, 0, 2, GL_FLOAT, GL_FALSE, 0 );
		glVertexArrayVertexBuffer( vao, 0, vbo, 0, sizeof( Vec2f ) );
		glVertexArrayAttribBinding( vao, 0, 0 );

		// ===== EBO =====
		glCreateBuffers( 1, &ebo );
		glNamedBufferData( ebo, indicesSommets.size() * sizeof( GLuint ), indicesSommets.data(), GL_STATIC_DRAW );
		glVertexArrayElementBuffer( vao, ebo );
	}

	void LabWork6::shadingPass()
	{
		glDisable(GL_DEPTH_TEST);
		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, _fboGamma);

		glClear(GL_COLOR_BUFFER_BIT);

		for ( int i = 0; i < GB_DEPTH; ++i ){
			glBindTextureUnit(i, _gBufferTextures [i]);
		}

		const Vec3f lightPosView = Vec3f( 0.f, 0.f, 0.f );
        glProgramUniform3fv( _shadingPassProgram, _uLightPos, 1, glm::value_ptr( lightPosView ) );
		

		glUseProgram(_shadingPassProgram);

		glBindVertexArray(vao);
		glDrawElements( GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0 );
		glBindVertexArray( 0 );

	}

	bool LabWork6::prepareGammaFbo()
	{
		
        glCreateFramebuffers( 1, &_fboGamma );
        glCreateTextures( GL_TEXTURE_2D, 1, &_fboGammaTexture );
		glTextureStorage2D( _fboGammaTexture, 1, GL_RGBA32F, _windowWidth, _windowHeight );
		glTextureParameteri( _fboGammaTexture, GL_TEXTURE_MIN_FILTER, GL_NEAREST );
		glTextureParameteri( _fboGammaTexture, GL_TEXTURE_MAG_FILTER, GL_NEAREST );

		glNamedFramebufferTexture( _fboGamma, GL_COLOR_ATTACHMENT0, _fboGammaTexture, 0 );

		if ( glCheckNamedFramebufferStatus( _fboGamma, GL_DRAW_FRAMEBUFFER ) != GL_FRAMEBUFFER_COMPLETE )
		{
			std::cerr << "Erreur : FBO du Gamma incomplet" << std::endl;
			return false;
		}

		return true;
	}

	void LabWork6::gammaPass()
	{
		glDisable(GL_DEPTH_TEST);
		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);

		glClear(GL_COLOR_BUFFER_BIT);

		glBindTextureUnit(0, _fboGammaTexture);

		glUseProgram(_gammaPassProgram);

		glBindVertexArray(vao);
		glDrawElements( GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0 );
		glBindVertexArray( 0 );
	}

	bool LabWork6::initGammaPassProgram()
	{
		// ===== Shaders =====
		const std::string vertexShaderStr	= readFile( _shaderFolder + "shading_pass.vert" );
		const std::string fragmentShaderStr = readFile( _shaderFolder + "gamma_pass.frag" );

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
		_gammaPassProgram = glCreateProgram();
		glAttachShader( _gammaPassProgram, vertexShader );
		glAttachShader( _gammaPassProgram, fragmentShader );
		glLinkProgram( _gammaPassProgram);
		
		
        
		GLint linked;
		glGetProgramiv( _gammaPassProgram, GL_LINK_STATUS, &linked );
		glDeleteShader( vertexShader );
		glDeleteShader( fragmentShader );
		
		if ( !linked )
		{
			glGetProgramInfoLog( _gammaPassProgram, sizeof( log ), NULL, log );
			std::cerr << "Error linking gamma pass program: " << log << std::endl;
			return false;
		}

		return true;
	}
	

	

} // namespace M3D_ISICG