//
//  file_system.cpp
//  acme_macos
//
//  Created by Camilo Sasuke Thomas Borregaard Sørensen on 18/08/21.
// From windowing_ios by camilo on 2022-05-11 06:20 PM <3ThomasBorregaardSorensen!!
#include "framework.h"
#include "acme/filesystem/filesystem/file_system.h"
#include "file_system.h"
#include "acme/filesystem/filesystem/path_system.h"


string apple_get_executable_path();
::e_status ns_cloud_get_data_with_container_id(void ** pp, long & length, const char * path, const char * container);
::e_status ns_cloud_set_data_with_container_id(const char * path, const char * container, const void * data, long length);


namespace acme_apple
{

   
   file_system::file_system()
   {

//      m_pplatformfile = this;

   }


   file_system::~file_system()
   {


   }


   ::file::path file_system::module()
   {

      ::file::path path = apple_get_executable_path();

      return path;

   }


   ::memory file_system::get_app_cloud_data(const ::file::path & path, const char * pszContainerId)
   {
      ::string name;
      ::string container(pszContainerId);
      path_system()->defer_get_icloud_container_path_name(name, container, path);

      void * data = nullptr;
      long length = 0;
      auto status = ns_cloud_get_data_with_container_id(&data, length, name.c_str(), container.c_str());
      ::memory result;
      try
      {
         if (status.failed())
            throw ::exception(status);
         if (data)
            result.assign(data, length);
      }
      catch (...)
      {
         ::free(data);
         throw;
      }
      ::free(data);
      return result;
   }


   void file_system::put_app_cloud_data(const ::file::path & path, const char * pszContainerId, const ::block & block)
   {
      ::string name;
      ::string container(pszContainerId);
      path_system()->defer_get_icloud_container_path_name(name, container, path);
      auto status = ns_cloud_set_data_with_container_id(name.c_str(), container.c_str(), block.data(), block.size());
      if (status.failed())
         throw ::exception(status);
   }


} // namespace acme_ios



