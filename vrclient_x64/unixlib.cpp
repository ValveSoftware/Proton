#include <string>
#include <unordered_map>

#include "unix_private.h"

#include <winternl.h>
#include <dlfcn.h>
#include <pthread.h>
#include <stdlib.h>

#if 0
#pragma makedep unix
#endif

WINE_DEFAULT_DEBUG_CHANNEL(vrclient);

static void *(*p_HmdSystemFactory)( const char *name, int *return_code );
static void *(*p_VRClientCoreFactory)( const char *name, int *return_code );

static PFN_vkCreateInstance p_vkCreateInstance;
static PFN_vkDestroyInstance p_vkDestroyInstance;
static PFN_vkEnumeratePhysicalDevices p_vkEnumeratePhysicalDevices;
PFN_vkGetPhysicalDeviceProperties p_vkGetPhysicalDeviceProperties;
PFN_vkEnumerateDeviceExtensionProperties p_vkEnumerateDeviceExtensionProperties;
PFN_vkEnumerateInstanceExtensionProperties p_vkEnumerateInstanceExtensionProperties;

static void *vulkan;

BOOL load_vulkan(void)
{
    if (vulkan) return TRUE;
    if (!(vulkan = dlopen( "libvulkan.so.1", RTLD_NOW )) &&
        !(vulkan = dlopen( "libvulkan.so", RTLD_NOW )))
    {
        ERR( "Unable to open libvulkan.so.1\n" );
        return FALSE;
    }

#define LOAD_FUNC( name )                                                       \
    if (!(p_##name = (decltype(p_##name))dlsym( vulkan, #name )))               \
    {                                                                           \
        ERR( "%s not found.\n", #name );                                        \
        dlclose( vulkan );                                                      \
        vulkan = NULL;                                                          \
        return FALSE;                                                           \
    }

    LOAD_FUNC( vkCreateInstance )
    LOAD_FUNC( vkDestroyInstance )
    LOAD_FUNC( vkEnumeratePhysicalDevices )
    LOAD_FUNC( vkGetPhysicalDeviceProperties )
    LOAD_FUNC( vkEnumerateDeviceExtensionProperties )
    LOAD_FUNC( vkEnumerateInstanceExtensionProperties )

#undef LOAD_FUNC

    return TRUE;
}

static void *vrclient;

static UINT asciiz_to_unicode( WCHAR *dst, const char *src )
{
    WCHAR *p = dst;
    while ((*p++ = *src++));
    return (p - dst) * sizeof(WCHAR);
}

static BOOL set_reg_value( HKEY hkey, const WCHAR *name, UINT type, const void *value, DWORD count )
{
    unsigned short name_size = name ? lstrlenW( name ) * sizeof(WCHAR) : 0;
    UNICODE_STRING nameW = { name_size, name_size, (WCHAR *)name };
    return !NtSetValueKey( hkey, &nameW, 0, type, value, count );
}

static void set_reg_ascii_dword( HKEY hkey, const char *name, DWORD value )
{
    WCHAR nameW[64], valueW[128];
    asciiz_to_unicode( nameW, name );
    set_reg_value( hkey, nameW, REG_DWORD, &value, sizeof(value) );
}

static void set_reg_ascii_str( HKEY hkey, const char *name, const char *value )
{
    size_t len = strlen( value ) + 1;
    WCHAR nameW[64], *valueW;

    if (!(valueW = (WCHAR *)malloc( len * sizeof(*valueW) ))) return;
    asciiz_to_unicode( valueW, value );
    asciiz_to_unicode( nameW, name );
    set_reg_value( hkey, nameW, REG_SZ, valueW, len * sizeof(*valueW) );
    free( valueW );
}

static int parse_extensions( const char *extensions, char ***list )
{
    uint32_t count = 0, o = 0;
    char *ptr, *str, **entry;

    *list = NULL;
    if (!(ptr = str = strdup( extensions ))) return 0;
    for (ptr = str; *ptr;) if (*ptr++ == ' ') count++;
    if (ptr != str) count++;

    *list = entry = (char **)malloc( (count + 1) * sizeof(*list) );
    for (*entry++ = ptr = str; *ptr;) if (*ptr++ == ' ') { ptr[-1] = 0; *entry++ = ptr; }
    *entry = NULL;

    return count;
}

static void filter_extensions( char **exts, unsigned int *ext_count, VkExtensionProperties *supported_exts,
                               uint32_t supported_ext_count )
{
    unsigned int i, j;

    for (i = 0; i < *ext_count; ++i)
    {
        for (j = 0; j < supported_ext_count; ++j)
        {
            if (!strcasecmp(supported_exts[j].extensionName, exts[i])) break;
        }
        if (j < supported_ext_count) continue;

        WARN( "Extension %s is not supported, skipping.\n", debugstr_a(exts[i]) );
        --*ext_count;
        memmove( &exts[i], &exts[i + 1], (*ext_count - i) * sizeof(exts[i]) );
        --i;
    }
}

static void map_extensions( char **buffer, char **exts, unsigned int ext_count, bool map = true )
{
    static struct
    {
        const char *unix_ext;
        const char *win32_ext;
    }
    map_extensions[] =
    {
        { "VK_KHR_external_memory_fd", "VK_KHR_external_memory_win32" },
        { "VK_KHR_external_semaphore_fd", "VK_KHR_external_semaphore_win32" },
        { "VK_KHR_external_fence_fd", "VK_KHR_external_fence_win32" },
    };
    int i, j, len;
    char *p;
    const char *mapped_ext;

    len = strlen( *buffer );
    free( *buffer );
    p = *buffer = (char *)calloc( 1, len + 1 + ARRAY_SIZE(map_extensions) * 10 );
    for (i = 0; i < ext_count; ++i)
    {
        TRACE("%s\n", exts[i]);
        mapped_ext = exts[i];
        if (map)
        {
            for (j = 0; j < ARRAY_SIZE(map_extensions); ++j)
            {
                if (!strcasecmp( exts[i], map_extensions[j].unix_ext ))
                {
                    mapped_ext = map_extensions[j].win32_ext;
                    break;
                }
            }
        }
        if (i) *p++ = ' ';
        strcpy( p, mapped_ext );
        p += strlen( p );
    }
}

static int vk_device_rank( VkPhysicalDeviceType type )
{
    switch (type)
    {
        case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU: return 3;
        case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU: return 2;
        default: return 0;
    }
}

template< typename Params >
static NTSTATUS vrclient_init_registry( Params *params, bool wow64 )
{
    VkApplicationInfo app_info =
    {
        .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .pApplicationName = "proton_vrhelper",
        .applicationVersion = 1,
        .pEngineName = "proton_vrhelper",
        .engineVersion = 1,
        .apiVersion = VK_MAKE_VERSION(1, 1, 0),
    };
    VkInstanceCreateInfo inst_info =
    {
        .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pApplicationInfo = &app_info,
    };

    static const unsigned int ext_bufsize = 4096;
    u_IVRRuntimeInformation_IVRRuntimeInformation_001 *runtime_info = nullptr;
    uint32_t error, device_count;
    u_IVRClientCore_IVRClientCore_003 *client_core = nullptr;
    u_IVRCompositor_IVRCompositor_028 *compositor = nullptr;
    VkPhysicalDevice *phys_devices = NULL;
    VkPhysicalDeviceProperties prop = {};
    char *buffer = NULL, *new_buffer, *p;
    VkInstance vk_instance = NULL;
    BOOL vr_initialized = FALSE;
    HMODULE hvulkan = NULL;
    DWORD vr_status = ~0u;
    unsigned int length;
    HMODULE hwineopenxr;
    void *lib_vrclient;
    void *unix_handle;
    UINT hmd_present;
    int return_code;
    unsigned int i;
    VkResult res;
    uint32_t supported_ext_count, ext_count;
    VkExtensionProperties *supported_exts;
    char **list, *list_ptr;
    int best_device_rank;

    TRACE( "Starting VR info initialization.\n" );

    if (!load_vulkan()) return 0;

    if (!(client_core = (u_IVRClientCore_IVRClientCore_003 *)p_VRClientCoreFactory( "IVRClientCore_003", &return_code )))
    {
        ERR( "Could not get IVRClientCore, error %d.\n", return_code );
        goto failed;
    }

    /* Without overriding the app_key vrclient waits 2 seconds for a valid appkey before returning. */
    if ((error = client_core->Init( VRApplication_Background, NULL )))
    {
        if (error == VRInitError_Init_NoServerForBackgroundApp) TRACE( "VR server is not available.\n" );
        else ERR( "VR init failed, error %u.\n", error );
        if ((runtime_info = (u_IVRRuntimeInformation_IVRRuntimeInformation_001 *)client_core->GetGenericInterface( "IVRRuntimeInformation_001", &error )))
            TRACE( "Got IVRRuntimeInformation.\n" );
        else
            goto failed;
    }

    hmd_present = !!client_core->BIsHmdPresent();
    TRACE( "hmd_present %#x.\n", hmd_present );
    set_reg_ascii_dword( params->vr_key, "is_hmd_present", hmd_present );

    if (!runtime_info && !(compositor = (u_IVRCompositor_IVRCompositor_028 *)client_core->GetGenericInterface( "IVRCompositor_028", &error )))
    {
        ERR( "Could not get compositor, error %u.\n", error );
        goto failed;
    }

    if (compositor)
    {
        length = compositor->GetVulkanInstanceExtensionsRequired( nullptr, 0 );
        if (!(buffer = (char *)malloc( length ))) goto failed;
        *buffer = 0;
        compositor->GetVulkanInstanceExtensionsRequired( buffer, length );
    }
    else
    {
        length = ext_bufsize;
        buffer = (char *)malloc( length );
        *buffer = 0;
        if (runtime_info->GetRequestedVulkanInstanceExtensions( 0, length, buffer, &length ))
        {
            TRACE( "GetRequestedVulkanInstanceExtensions(0) buffer %s, length %u.\n", debugstr_a(buffer), length );
            if (length < ext_bufsize - 1 && runtime_info->GetRequestedVulkanInstanceExtensions( 1, 0, NULL, &length ) && length > 1)
            {
                strcat( buffer, " " );
                length = strlen( buffer );
                runtime_info->GetRequestedVulkanInstanceExtensions( 1, ext_bufsize - length - 1, buffer + length, &length );
                TRACE( "GetRequestedVulkanInstanceExtensions(1) buffer %s, length %u.\n", debugstr_a(buffer), length );
            }
        }
        else
        {
            ERR( "GetRequestedVulkanInstanceExtensions(0) failed.\n" );
            free( buffer );
            goto failed;
        }
    }

    supported_ext_count = 0;
    if (p_vkEnumerateInstanceExtensionProperties( NULL, &supported_ext_count, NULL)) goto failed;
    supported_exts = (VkExtensionProperties *)malloc( supported_ext_count * sizeof(*supported_exts) );
    if (p_vkEnumerateInstanceExtensionProperties( NULL, &supported_ext_count, supported_exts)) goto failed;

    list_ptr = NULL;
    ext_count = parse_extensions( buffer, &list );
    if (list) list_ptr = list[0];
    filter_extensions( list, &ext_count, supported_exts, supported_ext_count );

    inst_info.enabledExtensionCount = ext_count;
    inst_info.ppEnabledExtensionNames = list;
    res = p_vkCreateInstance( &inst_info, NULL, &vk_instance );

    map_extensions( &buffer, list, ext_count, false );
    set_reg_ascii_str( params->vr_key, "unmapped_openvr_vulkan_instance_extensions", buffer );
    map_extensions( &buffer, list, ext_count );

    TRACE( "Instance extensions %s.\n", buffer );
    set_reg_ascii_str( params->vr_key, "openvr_vulkan_instance_extensions", buffer );

    free( list_ptr );
    free( list );
    free( supported_exts );
    free( buffer );

    if (res != VK_SUCCESS)
    {
        ERR( "Could not create VK instance, res %d.\n", res );
        goto failed;
    }

    if ((res = p_vkEnumeratePhysicalDevices( vk_instance, &device_count, NULL )) != VK_SUCCESS)
    {
        ERR( "Could not enumerate physical devices, res %d.\n", res );
        goto failed;
    }
    if (!(phys_devices = (VkPhysicalDevice *)malloc( device_count * sizeof(*phys_devices) ))) goto failed;
    if ((res = p_vkEnumeratePhysicalDevices( vk_instance, &device_count, phys_devices )) != VK_SUCCESS)
    {
        ERR( "Could not enumerate physical devices, res %d.\n", res );
        goto failed;
    }

    best_device_rank = 0;
    for (i = 0; i < device_count; ++i)
    {
        char name[256], *buffer;
        int device_rank;

        p_vkGetPhysicalDeviceProperties( phys_devices[i], &prop );
        if (prop.apiVersion < VK_MAKE_VERSION( 1, 1, 0 ))
        {
            TRACE( "Skipping Vulkan 1.0 adapter %s.\n", prop.deviceName );
            continue;
        }

        supported_ext_count = 0;
        if (p_vkEnumerateDeviceExtensionProperties( phys_devices[i], NULL, &supported_ext_count, NULL)) goto failed;
        supported_exts = (VkExtensionProperties *)malloc( supported_ext_count * sizeof(*supported_exts) );
        if (p_vkEnumerateDeviceExtensionProperties( phys_devices[i], NULL, &supported_ext_count, supported_exts)) goto failed;

        if (compositor)
        {
            length = compositor->GetVulkanDeviceExtensionsRequired( phys_devices[i], nullptr, 0 );
            if (!(buffer = (char *)malloc( length ))) goto failed;
            *buffer = 0;
            compositor->GetVulkanDeviceExtensionsRequired( phys_devices[i], buffer, length );
        }
        else
        {
            length = ext_bufsize;
            buffer = (char *)malloc( length );

            *buffer = 0;
            if (runtime_info->GetRequestedVulkanDeviceExtensions( 0, length, buffer, &length ))
            {
                TRACE( "GetRequestedVulkanDeviceExtensions(0) buffer %s, length %u.\n", debugstr_a(buffer), length );
                if (length < ext_bufsize - 1 && runtime_info->GetRequestedVulkanDeviceExtensions( 1, 0, NULL, &length ) && length > 1)
                {
                    strcat( buffer, " " );
                    length = strlen( buffer );
                    runtime_info->GetRequestedVulkanDeviceExtensions( 1, ext_bufsize - length - 1, buffer + length, &length );
                    TRACE( "GetRequestedVulkanDeviceExtensions(1) buffer %s, length %u.\n", debugstr_a(buffer), length );
                }
            }
            else
            {
                ERR( "GetRequestedVulkanDeviceExtensions(0) failed.\n" );
                free( buffer );
                continue;
            }
        }
        list_ptr = NULL;
        ext_count = parse_extensions( buffer, &list );
        if (list) list_ptr = list[0];
        filter_extensions( list, &ext_count, supported_exts, supported_ext_count );
        if (!compositor && (device_rank = vk_device_rank( prop.deviceType )) > best_device_rank)
        {
            /* if compositor is not running and we are getting extensions through runtime_info, set the values for
             * wineopenxr. */
            sprintf( name, "unmapped_PCIID:%04x:%04x", prop.vendorID, (uint16_t)prop.deviceID );
            set_reg_ascii_str( params->vr_key, "best_guess_vr_device", name );
            map_extensions( &buffer, list, ext_count, false );
            set_reg_ascii_str( params->vr_key, name, buffer );
            best_device_rank = device_rank;
        }
        map_extensions( &buffer, list, ext_count );

        sprintf( name, "PCIID:%04x:%04x", prop.vendorID, (uint16_t)prop.deviceID );
        TRACE( "%s: %s.\n", name, buffer );
        set_reg_ascii_str( params->vr_key, name, buffer );

        free( list_ptr );
        free( list );
        free( supported_exts );
        free( buffer );
    }

    free( phys_devices );
    p_vkDestroyInstance( vk_instance, NULL );

    client_core->Cleanup();
    params->_ret = true;
    dlclose( vulkan );
    vulkan = NULL;
    return 0;

failed:
    free( phys_devices );
    if (vk_instance) p_vkDestroyInstance( vk_instance, NULL );
    if (client_core) client_core->Cleanup();
    dlclose( vulkan );
    vulkan = NULL;
    return 0;
}

template< typename Params >
static NTSTATUS vrclient_init( Params *params, bool wow64 )
{

    params->_ret = false;

    if (vrclient)
    {
        params->_ret = true;
        return 0;
    }

#if defined(__x86_64__)
    static const char arch_dir[] = "/linux64";
#elif defined(__aarch64__)
    static const char arch_dir[] = "/linuxarm64";
#else
    static const char arch_dir[] = "";
#endif

    std::string vrclient_path = std::string( params->runtime_unix_path ) + "/bin" + arch_dir + "/vrclient.so";
    if (!(vrclient = dlopen( vrclient_path.c_str(), RTLD_NOW )))
    {
        TRACE( "unable to load %s\n", vrclient_path.c_str() );
        return 0;
    }

#define LOAD_FUNC( x )                                      \
    if (!(p_##x = (decltype(p_##x))dlsym( vrclient, #x )))  \
    {                                                       \
        ERR( "unable to load " #x "\n" );                   \
        return 0;                                          \
    }

    LOAD_FUNC( HmdSystemFactory );
    LOAD_FUNC( VRClientCoreFactory );

#undef LOAD_FUNC

    params->_ret = true;
    return 0;
}

template< typename Params >
static NTSTATUS vrclient_unload( Params *params, bool wow64 )
{
    if (vrclient) dlclose( vrclient );
    vrclient = NULL;
    p_HmdSystemFactory = NULL;
    p_VRClientCoreFactory = NULL;
    if (vulkan) dlclose( vulkan );
    vulkan = NULL;
    return 0;
}

template< typename Params >
static NTSTATUS vrclient_HmdSystemFactory( Params *params, bool wow64 )
{
    params->_ret = p_HmdSystemFactory( params->name, params->return_code );
    return 0;
}

template< typename Params >
static NTSTATUS vrclient_VRClientCoreFactory( Params *params, bool wow64 )
{
    params->_ret = p_VRClientCoreFactory( params->name, params->return_code );
    return 0;
}

template< typename Iface, typename Params >
static NTSTATUS IVRTrackedCamera_GetVideoStreamFrame( Iface *iface, Params *params, bool wow64 )
{
    using w_camera_type = std::remove_const_t< std::remove_reference_t< decltype(*params->_ret) > >;
    u_CameraVideoStreamFrame_t_0914 camera = *iface->GetVideoStreamFrame( params->nDeviceIndex );
    *(w_camera_type *)(&*params->_ret) = camera;
    return 0;
}

namespace std
{
template<> struct hash< struct u_buffer >
{
    using argument_type = struct u_buffer;
    using result_type = std::size_t;
    result_type operator()( argument_type const& buf ) const { return buf.ptr; }
};
}

static pthread_mutex_t buffer_cache_lock = PTHREAD_MUTEX_INITIALIZER;
static std::unordered_map< struct u_buffer, void * > buffer_cache;

template< typename Params >
static NTSTATUS vrclient_get_unix_buffer( Params *params, bool wow64 )
{
    struct cache_entry *entry;
    struct rb_entry *ptr;

    pthread_mutex_lock( &buffer_cache_lock );
    auto iter = buffer_cache.find( params->buf );
    if (iter != buffer_cache.end()) params->ptr = iter->second;
    else
    {
        memcpy( params->ptr, (char *)params->buf, params->buf.len );
        buffer_cache[params->buf] = params->ptr;
    }
    pthread_mutex_unlock( &buffer_cache_lock );

    return 0;
}

#if defined(__x86_64__) || defined(__aarch64__)
#define VRCLIENT_UNIX_WOW64_FUNC( name ) \
    NTSTATUS wow64_ ## name( void *args ) { return name( (struct wow64_ ## name ## _params *)args, true ); }
#else /* defined(__x86_64__) || defined(__aarch64__) */
#define VRCLIENT_UNIX_WOW64_FUNC( name )
#endif /* defined(__x86_64__) || defined(__aarch64__) */

#define VRCLIENT_UNIX_FUNC( name ) \
    NTSTATUS name( void *args ) { return name( (struct name ## _params *)args, false ); } \
    VRCLIENT_UNIX_WOW64_FUNC( name )

VRCLIENT_UNIX_FUNC( vrclient_init );
VRCLIENT_UNIX_FUNC( vrclient_init_registry );
VRCLIENT_UNIX_FUNC( vrclient_unload );
VRCLIENT_UNIX_FUNC( vrclient_HmdSystemFactory );
VRCLIENT_UNIX_FUNC( vrclient_VRClientCoreFactory );
VRCLIENT_UNIX_FUNC( vrclient_get_unix_buffer );

VRCLIENT_UNIX_IMPL( IVRTrackedCamera, 001, GetVideoStreamFrame );

/* manual conversion functions */
static void *alloc_low_mem( ULONG_PTR size )
{
    SYSTEM_BASIC_INFORMATION info;
    ULONG_PTR zero_bits;
    void *ret = NULL;

    NtQuerySystemInformation(SystemEmulationBasicInformation, &info, sizeof(info), NULL);
    zero_bits = (ULONG_PTR)info.HighestUserAddress | 0x7fffffff;
    NtAllocateVirtualMemory( GetCurrentProcess(), &ret, zero_bits, &size, MEM_COMMIT, PAGE_READWRITE );
    return ret;
}

#if defined(__x86_64__) || defined(__aarch64__)
w32_HiddenAreaMesh_t::operator u64_HiddenAreaMesh_t() const
{
    u64_HiddenAreaMesh_t ret;
    ret.pVertexData = this->pVertexData;
    ret.unTriangleCount = this->unTriangleCount;
    return ret;
}

u64_HiddenAreaMesh_t::operator w32_HiddenAreaMesh_t() const
{
    w32_HiddenAreaMesh_t ret;
    HmdVector2_t *ret_ptr;
    unsigned int size;

    size = this->unTriangleCount * 3 * sizeof(*this->pVertexData);
    ret_ptr = (HmdVector2_t *)alloc_low_mem( size );
    memcpy( ret_ptr, this->pVertexData, size );
    ret.pVertexData = ret_ptr;
    ret.unTriangleCount = this->unTriangleCount;
    return ret;
}

static uint8_t *copy_texture_map_data( const uint8_t *src, unsigned int width, unsigned int height, unsigned int mips,
                                       int format )
{
    unsigned int size = 0, i;
    uint8_t *ret;

    if (format) FIXME( "Unhandled format %d.\n", format );

    for (i = 0; i < mips; ++i)
    {
        size += width * height;
        if (width > 1) width >>= 1;
        if (height > 1) height >>= 1;
    }
    size *= 4;
    ret = (uint8_t *)alloc_low_mem( size );
    memcpy( ret, src, size );
    return ret;
}

w32_RenderModel_TextureMap_t_1237::operator u64_RenderModel_TextureMap_t_1237() const
{
    u64_RenderModel_TextureMap_t_1237 ret;
    ret.unWidth = this->unWidth;
    ret.unHeight = this->unHeight;
    ret.rubTextureMapData = this->rubTextureMapData;
    ret.format = this->format;
    ret.unMipLevels = this->unMipLevels;
    return ret;
}

u64_RenderModel_TextureMap_t_1237::operator w32_RenderModel_TextureMap_t_1237() const
{
    w32_RenderModel_TextureMap_t_1237 ret;
    ret.unWidth = this->unWidth;
    ret.unHeight = this->unHeight;
    ret.rubTextureMapData = copy_texture_map_data( this->rubTextureMapData, unWidth, unHeight, unMipLevels, format );
    ret.format = this->format;
    ret.unMipLevels = this->unMipLevels;
    return ret;
}

w32_RenderModel_TextureMap_t_11111::operator u64_RenderModel_TextureMap_t_11111() const
{
    u64_RenderModel_TextureMap_t_11111 ret;
    ret.unWidth = this->unWidth;
    ret.unHeight = this->unHeight;
    ret.rubTextureMapData = this->rubTextureMapData;
    ret.format = this->format;
    return ret;
}

u64_RenderModel_TextureMap_t_11111::operator w32_RenderModel_TextureMap_t_11111() const
{
    w32_RenderModel_TextureMap_t_11111 ret;
    ret.unWidth = this->unWidth;
    ret.unHeight = this->unHeight;
    ret.rubTextureMapData = copy_texture_map_data( this->rubTextureMapData, unWidth, unHeight, 1, format );
    ret.format = this->format;
    return ret;
}

w32_RenderModel_TextureMap_t_090::operator u64_RenderModel_TextureMap_t_090() const
{
    u64_RenderModel_TextureMap_t_090 ret;
    ret.unWidth = this->unWidth;
    ret.unHeight = this->unHeight;
    ret.rubTextureMapData = this->rubTextureMapData;
    return ret;
}

u64_RenderModel_TextureMap_t_090::operator w32_RenderModel_TextureMap_t_090() const
{
    w32_RenderModel_TextureMap_t_090 ret;
    ret.unWidth = this->unWidth;
    ret.unHeight = this->unHeight;
    ret.rubTextureMapData = copy_texture_map_data( this->rubTextureMapData, unWidth, unHeight, 1, 0 );
    return ret;
}

w32_RenderModel_t_0912::operator u64_RenderModel_t_0912() const
{
    u64_RenderModel_t_0912 ret;
    ret.rVertexData = this->rVertexData;
    ret.unVertexCount = this->unVertexCount;
    ret.rIndexData = this->rIndexData;
    ret.unTriangleCount = this->unTriangleCount;
    ret.diffuseTextureId = this->diffuseTextureId;
    return ret;
}

u64_RenderModel_t_0912::operator w32_RenderModel_t_0912() const
{
    w32_RenderModel_t_0912 ret;
    unsigned int size;
    BYTE *data;

    size = unVertexCount * sizeof(*rVertexData) + unTriangleCount * 3 * sizeof(*rIndexData);
    data = (BYTE *)alloc_low_mem( size );
    ret.rVertexData = (RenderModel_Vertex_t *)data;
    memcpy( data, this->rVertexData, unVertexCount * sizeof(*rVertexData) );
    data += unVertexCount * sizeof(*rVertexData);
    ret.unVertexCount = this->unVertexCount;
    ret.rIndexData = (uint16_t *)data;
    memcpy( data, this->rIndexData, unTriangleCount * 3 * sizeof(*rIndexData) );
    ret.unTriangleCount = this->unTriangleCount;

    ret.diffuseTextureId = this->diffuseTextureId;
    return ret;
}

w32_RenderModel_t_090::operator u64_RenderModel_t_090() const
{
    u64_RenderModel_t_090 ret;
    ret.ulInternalHandle = this->ulInternalHandle;
    ret.rVertexData = this->rVertexData;
    ret.unVertexCount = this->unVertexCount;
    ret.rIndexData = this->rIndexData;
    ret.unTriangleCount = this->unTriangleCount;
    ret.diffuseTexture = this->diffuseTexture;
    return ret;
}

u64_RenderModel_t_090::operator w32_RenderModel_t_090() const
{
    w32_RenderModel_t_090 ret;
    unsigned int size;
    BYTE *data;

    ret.ulInternalHandle = this->ulInternalHandle;

    size = unVertexCount * sizeof(*rVertexData) + unTriangleCount * 3 * sizeof(*rIndexData);
    data = (BYTE *)alloc_low_mem( size );
    ret.rVertexData = (RenderModel_Vertex_t *)data;
    memcpy( data, this->rVertexData, unVertexCount * sizeof(*rVertexData) );
    data += unVertexCount * sizeof(*rVertexData);
    ret.unVertexCount = this->unVertexCount;
    ret.rIndexData = (uint16_t *)data;
    memcpy( data, this->rIndexData, unTriangleCount * 3 * sizeof(*rIndexData) );
    ret.unTriangleCount = this->unTriangleCount;

    ret.diffuseTexture = this->diffuseTexture;
    return ret;
}
#endif
