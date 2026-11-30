#include "triangle_mesh.hpp"
#include "glm/gtc/type_ptr.hpp"
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <iostream>

namespace M3D_ISICG
{
	TriangleMesh::TriangleMesh( const std::string &				  p_name,
								const std::vector<Vertex> &		  p_vertices,
								const std::vector<unsigned int> & p_indices,
								const Material &				  p_material ) :
		_name( p_name ),
		_vertices( p_vertices ), _indices( p_indices ), _material( p_material )
	{
		_vertices.shrink_to_fit();
		_indices.shrink_to_fit();
		_setupGL();
	}

	void TriangleMesh::render( const GLuint p_glProgram) const
	{
		const GLint ambientLoc = glGetUniformLocation( p_glProgram, "uAmbient" );
		glProgramUniform3fv( p_glProgram, ambientLoc, 1, glm::value_ptr( _material._ambient ) );

		const GLint diffuseLoc = glGetUniformLocation( p_glProgram, "uDiffuse" );
		glProgramUniform3fv( p_glProgram, diffuseLoc, 1, glm::value_ptr( _material._diffuse ) );

		const GLint specularLoc = glGetUniformLocation( p_glProgram, "uSpecular" );
		glProgramUniform3fv( p_glProgram, specularLoc, 1, glm::value_ptr( _material._specular ) );

		const GLint shininessLoc = glGetUniformLocation( p_glProgram, "uShininess" );
		glProgramUniform1f( p_glProgram, shininessLoc, _material._shininess );

		const GLint hasDiffuseMapLoc = glGetUniformLocation( p_glProgram, "uHasDiffuseMap" );
		glProgramUniform1i( p_glProgram, hasDiffuseMapLoc, _material._hasDiffuseMap );

		const GLint hasAmbientMapLoc = glGetUniformLocation( p_glProgram, "uHasAmbientMap" );
		glProgramUniform1i( p_glProgram, hasAmbientMapLoc, _material._hasAmbientMap );

		const GLint hasSpecularMapLoc = glGetUniformLocation( p_glProgram, "uHasSpecularMap" );
		glProgramUniform1i( p_glProgram, hasSpecularMapLoc, _material._hasSpecularMap );

		const GLint hasShininessMapLoc = glGetUniformLocation( p_glProgram, "uHasShininessMap" );
		glProgramUniform1i( p_glProgram, hasShininessMapLoc, _material._hasShininessMap );

		const GLint hasNormalMalLoc = glGetUniformLocation(p_glProgram, "uHasNormalMap");
		glProgramUniform1i(p_glProgram, hasNormalMalLoc, _material._hasNormalMap);

		if (_material._hasDiffuseMap)
		{
			glBindTextureUnit(1, _material._diffuseMap._id);
		}

		if (_material._hasAmbientMap)
		{
			glBindTextureUnit(2, _material._ambientMap._id);
		}

		if (_material._hasSpecularMap)
		{
			glBindTextureUnit(3, _material._specularMap._id);
		}

		if (_material._hasShininessMap)
		{
			glBindTextureUnit(4, _material._shininessMap._id);
		}

		if(_material._hasNormalMap)
		{
			glBindTextureUnit(5,_material._normalMap._id);
		}

		glBindVertexArray( _vao );
		glDrawElements( GL_TRIANGLES, static_cast<GLsizei>( _indices.size() ), GL_UNSIGNED_INT, nullptr );
		glBindVertexArray( 0 );

		if (_material._hasDiffuseMap)
		{
			glBindTextureUnit(1, 0);
		}

		if (_material._hasAmbientMap)
		{
			glBindTextureUnit(2, 0);
		}

		if( _material._hasSpecularMap)
		{
			glBindTextureUnit(3, 0);
		}
		if( _material._hasShininessMap)
		{
			glBindTextureUnit(4, 0);	
		}
		if(_material._hasNormalMap)
		{
			glBindTextureUnit(5,0);
		}

	}

	void TriangleMesh::cleanGL()
	{
		glDisableVertexArrayAttrib( _vao, 0 );
		glDisableVertexArrayAttrib( _vao, 1 );
		glDisableVertexArrayAttrib( _vao, 2 );
		glDisableVertexArrayAttrib( _vao, 3 );
		glDisableVertexArrayAttrib( _vao, 4 );
		glDeleteVertexArrays( 1, &_vao );
		glDeleteBuffers( 1, &_vbo );
		glDeleteBuffers( 1, &_ebo );
		glBindTextureUnit( 1, 0 );
	}

	void TriangleMesh::_setupGL()
	{
		glCreateBuffers( 1, &_vbo );
		glNamedBufferData( _vbo, _vertices.size() * sizeof( Vertex ), _vertices.data(), GL_STATIC_DRAW );

		glCreateBuffers( 1, &_ebo );
		glNamedBufferData( _ebo, _indices.size() * sizeof( unsigned int ), _indices.data(), GL_STATIC_DRAW );

		glCreateVertexArrays( 1, &_vao );

		glVertexArrayVertexBuffer( _vao, 0, _vbo, 0, sizeof( Vertex ) );

		glEnableVertexArrayAttrib( _vao, 0 );
		glVertexArrayAttribFormat( _vao, 0, 3, GL_FLOAT, GL_FALSE, offsetof( Vertex, _position ) );
		glVertexArrayAttribBinding( _vao, 0, 0 );

		glEnableVertexArrayAttrib( _vao, 1 );
		glVertexArrayAttribFormat( _vao, 1, 3, GL_FLOAT, GL_FALSE, offsetof( Vertex, _normal ) );
		glVertexArrayAttribBinding( _vao, 1, 0 );

		glEnableVertexArrayAttrib( _vao, 2 );
		glVertexArrayAttribFormat( _vao, 2, 2, GL_FLOAT, GL_FALSE, offsetof( Vertex, _texCoords ) );
		glVertexArrayAttribBinding( _vao, 2, 0 );

		glEnableVertexArrayAttrib( _vao, 3 );
		glVertexArrayAttribFormat( _vao, 3, 3, GL_FLOAT, GL_FALSE, offsetof( Vertex, _tangent ) );
		glVertexArrayAttribBinding( _vao, 3, 0 );

		glEnableVertexArrayAttrib( _vao, 4 );
		glVertexArrayAttribFormat( _vao, 4, 3, GL_FLOAT, GL_FALSE, offsetof( Vertex, _bitangent ) );
		glVertexArrayAttribBinding( _vao, 4, 0 );

		glVertexArrayElementBuffer( _vao, _ebo );
	}
	
} // namespace M3D_ISICG
