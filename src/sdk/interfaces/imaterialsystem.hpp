#pragma once

namespace sdk
{
	class IMaterial;

	class IMaterialSystem
	{
	public:

		// Placeholder for API revision
		virtual bool Connect(void* factory) = 0;
		virtual void Disconnect() = 0;
		virtual void* QueryInterface(const char* pInterfaceName) = 0;
		virtual void* Init() = 0;
		virtual void Shutdown() = 0;

		//---------------------------------------------------------
		// Initialization and shutdown
		//---------------------------------------------------------

		// Call this to initialize the material system
		// returns a method to create interfaces in the shader dll
		virtual void*	Init() = 0;

		// Call this to set an explicit shader version to use 
		// Must be called before Init().
		virtual void				SetShaderAPI(char const* pShaderAPIDLL) = 0;

		// Must be called before Init(), if you're going to call it at all...
		virtual void				SetAdapter(int nAdapter, int nFlags) = 0;

		// Call this when the mod has been set up, which may occur after init
		// At this point, the game + gamebin paths have been set up
		virtual void				ModInit() = 0;
		virtual void				ModShutdown() = 0;

		//---------------------------------------------------------
		//
		//---------------------------------------------------------
		virtual void					SetThreadMode(void* mode, int nServiceThread = -1) = 0;
		virtual void* GetThreadMode() = 0;
		virtual bool					IsRenderThreadSafe() = 0;
		virtual void					ExecuteQueued() = 0;

		//---------------------------------------------------------
		// Config management
		//---------------------------------------------------------

		virtual void* GetHardwareConfig(const char* pVersion, int* returnCode) = 0;


		// Call this before rendering each frame with the current config
		// for the material system.
		// Will do whatever is necessary to get the material system into the correct state
		// upon configuration change. .doesn't much else otherwise.
		virtual bool				UpdateConfig(bool bForceUpdate) = 0;

		// Force this to be the config; update all material system convars to match the state
		// return true if lightmaps need to be redownloaded
		virtual bool				OverrideConfig(const void config, bool bForceUpdate) = 0;

		// Get the current config for this video card (as last set by UpdateConfig)
		virtual const void* GetCurrentConfigForVideoCard() const = 0;

		// Gets *recommended* configuration information associated with the display card, 
		// given a particular dx level to run under. 
		// Use dxlevel 0 to use the recommended dx level.
		// The function returns false if an invalid dxlevel was specified

		// UNDONE: To find out all convars affected by configuration, we'll need to change
		// the dxsupport.pl program to output all column headers into a single keyvalue block
		// and then we would read that in, and send it back to the client
		virtual bool				GetRecommendedConfigurationInfo(int nDXLevel, void* pKeyValues) = 0;


		// -----------------------------------------------------------
		// Device methods
		// -----------------------------------------------------------

		// Gets the number of adapters...
		virtual int					GetDisplayAdapterCount() const = 0;

		// Returns the current adapter in use
		virtual int					GetCurrentAdapter() const = 0;

		// Returns info about each adapter
		virtual void				GetDisplayAdapterInfo(int adapter, void* info) const = 0;

		// Returns the number of modes
		virtual int					GetModeCount(int adapter) const = 0;

		// Returns mode information..
		virtual void				GetModeInfo(int adapter, int mode, void* info) const = 0;

		virtual void				AddModeChangeCallBack(void* func) = 0;

		// Returns the mode info for the current display device
		virtual void				GetDisplayMode(void* mode) const = 0;

		// Sets the mode...
		virtual bool				SetMode(void* hwnd, const void* config) = 0;

		virtual bool				SupportsMSAAMode(int nMSAAMode) = 0;

		// FIXME: REMOVE! Get video card identitier
		virtual const void* GetVideoCardIdentifier(void) const = 0;

		// Use this to spew information about the 3D layer 
		virtual void				SpewDriverInfo() const = 0;

		virtual void				GetDXLevelDefaults() = 0;

		// Get the image format of the back buffer. . useful when creating render targets, etc.
		virtual void				GetBackBufferDimensions(int& width, int& height) const = 0;
		virtual void*			GetBackBufferFormat() const = 0;

		virtual bool				SupportsHDRMode(void* nHDRModede) = 0;


		// -----------------------------------------------------------
		// Window methods
		// -----------------------------------------------------------

		// Creates/ destroys a child window
		virtual bool				AddView(void* hwnd) = 0;
		virtual void				RemoveView(void* hwnd) = 0;

		// Sets the view
		virtual void				SetView(void* hwnd) = 0;


		// -----------------------------------------------------------
		// Control flow
		// -----------------------------------------------------------

		virtual void				BeginFrame(float frameTime) = 0;
		virtual void				EndFrame() = 0;
		virtual void				Flush(bool flushHardware = false) = 0;

		/// FIXME: This stuff needs to be cleaned up and abstracted.
		// Stuff that gets exported to the launcher through the engine
		virtual void				SwapBuffers() = 0;

		// Flushes managed textures from the texture cacher
		virtual void				EvictManagedResources() = 0;

		virtual void				ReleaseResources(void) = 0;
		virtual void				ReacquireResources(void) = 0;


		// -----------------------------------------------------------
		// Device loss/restore
		// -----------------------------------------------------------

		// Installs a function to be called when we need to release vertex buffers + textures
		virtual void				AddReleaseFunc(void* func) = 0;
		virtual void				RemoveReleaseFunc(void* func) = 0;

		// Installs a function to be called when we need to restore vertex buffers
		virtual void				AddRestoreFunc(void* func) = 0;
		virtual void				RemoveRestoreFunc(void* func) = 0;

		// Release temporary HW memory...
		virtual void				ResetTempHWMemory(bool bExitingLevel = false) = 0;

		// For dealing with device lost in cases where SwapBuffers isn't called all the time (Hammer)
		virtual void				HandleDeviceLost() = 0;


		// -----------------------------------------------------------
		// Shaders
		// -----------------------------------------------------------

		// Used to iterate over all shaders for editing purposes
		// GetShaders returns the number of shaders it actually found
		virtual int					ShaderCount() const = 0;
		virtual int					GetShaders(int nFirstShader, int nMaxCount, void** ppShaderList) const = 0;

		// FIXME: Is there a better way of doing this?
		// Returns shader flag names for editors to be able to edit them
		virtual int					ShaderFlagCount() const = 0;
		virtual const char* ShaderFlagName(int nIndex) const = 0;

		// Gets the actual shader fallback for a particular shader
		virtual void				GetShaderFallback(const char* pShaderName, char* pFallbackShader, int nFallbackLength) = 0;


		// -----------------------------------------------------------
		// Material proxies
		// -----------------------------------------------------------

		virtual void* GetMaterialProxyFactory() = 0;

		// Sets the material proxy factory. Calling this causes all materials to be uncached.
		virtual void				SetMaterialProxyFactory(void* pFactory) = 0;


		// -----------------------------------------------------------
		// Editor mode
		// -----------------------------------------------------------

		// Used to enable editor materials. Must be called before Init.
		virtual void				EnableEditorMaterials() = 0;


		// -----------------------------------------------------------
		// Stub mode mode
		// -----------------------------------------------------------

		// Force it to ignore Draw calls.
		virtual void				SetInStubMode(bool bInStubMode) = 0;


		//---------------------------------------------------------
		// Debug support
		//---------------------------------------------------------

		virtual void				DebugPrintUsedMaterials(const char* pSearchSubString, bool bVerbose) = 0;
		virtual void				DebugPrintUsedTextures(void) = 0;

		virtual void				ToggleSuppressMaterial(char const* pMaterialName) = 0;
		virtual void				ToggleDebugMaterial(char const* pMaterialName) = 0;


		//---------------------------------------------------------
		// Misc features
		//---------------------------------------------------------
		//returns whether fast clipping is being used or not - needed to be exposed for better per-object clip behavior
		virtual bool				UsingFastClipping(void) = 0;

		virtual int					StencilBufferBits(void) = 0; //number of bits per pixel in the stencil buffer


		//---------------------------------------------------------
		// Material and texture management
		//---------------------------------------------------------

		// uncache all materials. .  good for forcing reload of materials.
		virtual void				UncacheAllMaterials() = 0;

		// Remove any materials from memory that aren't in use as determined
		// by the IMaterial's reference count.
		virtual void				UncacheUnusedMaterials(bool bRecomputeStateSnapshots = false) = 0;

		// Load any materials into memory that are to be used as determined
		// by the IMaterial's reference count.
		virtual void				CacheUsedMaterials() = 0;

		// Force all textures to be reloaded from disk.
		virtual void				ReloadTextures() = 0;

		// Reloads materials
		virtual void				ReloadMaterials(const char* pSubString = NULL) = 0;

		// Create a procedural material. The keyvalues looks like a VMT file
		virtual IMaterial* CreateMaterial(const char* pMaterialName, void* pVMTKeyValues) = 0;
		virtual IMaterial* FindMaterial(char const* pMaterialName, const char* pTextureGroupName, bool complain = true, const char* pComplainPrefix = NULL) = 0;
	};
}
