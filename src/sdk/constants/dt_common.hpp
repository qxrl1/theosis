#pragma once

namespace sdk::common 
{
	typedef enum
	{
		DPT_Int = 0,
		DPT_Float,
		DPT_Vector,
		DPT_VectorXY, // Only encodes the XY of a vector, ignores Z
		DPT_String,
		DPT_Array,	// An array of the base types (can't be of datatables).
		DPT_DataTable,
#if 0 // We can't ship this since it changes the size of DTVariant to be 20 bytes instead of 16 and that breaks MODs!!!
		DPT_Quaternion,
#endif

#ifdef SUPPORTS_INT64
		DPT_Int64,
#endif

		DPT_NUMSendPropTypes

	} SendPropType;
}
