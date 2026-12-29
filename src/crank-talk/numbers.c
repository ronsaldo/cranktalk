#include "crank-talk/context.h"
#include "crank-talk/message.h"
#include "crank-talk/string.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static void
crank_talk_Number_asFloat_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 1) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];

    double value = crank_talk_oop_numberAsFloat(self);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromFloat(primContext->context, value));
}

static void
crank_talk_Character_asInteger_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 1) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];

    uint32_t character = crank_talk_oop_decodeCharacter(self);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_encodeSmallInteger(character));
}

static void
crank_talk_Character_equals_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    if(!crank_talk_oop_isCharacter(operand))
        return crank_talk_Primitive_fail(primContext);

    uint32_t selfValue = crank_talk_oop_decodeCharacter(self);
    uint32_t operandValue = crank_talk_oop_decodeCharacter(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromBoolean(primContext->context, selfValue == operandValue));
}

static void
crank_talk_Character_lessThan_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    if(!crank_talk_oop_isCharacter(operand))
        return crank_talk_Primitive_fail(primContext);

    uint32_t selfValue = crank_talk_oop_decodeCharacter(self);
    uint32_t operandValue = crank_talk_oop_decodeCharacter(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromBoolean(primContext->context, selfValue < operandValue));
}

static void
crank_talk_Character_greaterThan_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    if(!crank_talk_oop_isCharacter(operand))
        return crank_talk_Primitive_fail(primContext);

    uint32_t selfValue = crank_talk_oop_decodeCharacter(self);
    uint32_t operandValue = crank_talk_oop_decodeCharacter(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromBoolean(primContext->context, selfValue > operandValue));
}

static void
crank_talk_Float_parseString_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    //crank_talk_oop_t floatClazz = primContext->arguments[0];
    crank_talk_oop_t floatString = primContext->arguments[1];

    size_t stringSize = crank_talk_object_getSizeInBytes(floatString);
    char *string = malloc(stringSize + 1);
    memcpy(string, crank_talk_oop_getBytesData(floatString), stringSize);
    string[stringSize] = 0;

    double floatValue = atof(string);
    free(string);

    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromFloat(primContext->context, floatValue));
}

static void
crank_talk_Float_infinity_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 1) return crank_talk_Primitive_fail(primContext);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromFloat(primContext->context, INFINITY));
}

static void
crank_talk_Float_negativeInfinity_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 1) return crank_talk_Primitive_fail(primContext);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromFloat(primContext->context, -INFINITY));
}

static void
crank_talk_Float_printOn_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t stream = primContext->arguments[1];

    double value = crank_talk_oop_asFloat(self);
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "%g", value);

    crank_talk_StringStream_insertCString(primContext->context, stream, buffer);
    if(!strchr(buffer, '.'))
        crank_talk_StringStream_insertCString(primContext->context, stream, ".0");

    return crank_talk_Primitive_return(primContext, self);
}

static void
crank_talk_Float_negated_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 1) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];

    double value = crank_talk_oop_asFloat(self);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromFloat(primContext->context, -value));
}

static void
crank_talk_Float_sqrt_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 1) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];

    double value = crank_talk_oop_asFloat(self);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromFloat(primContext->context, sqrt(value)));
}

static void
crank_talk_Float_add_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    double value = crank_talk_oop_asFloat(self);
    double operandValue = crank_talk_oop_numberAsFloat(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromFloat(primContext->context, value + operandValue));
}

static void
crank_talk_Float_minus_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    double value = crank_talk_oop_asFloat(self);
    double operandValue = crank_talk_oop_numberAsFloat(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromFloat(primContext->context, value - operandValue));
}

static void
crank_talk_Float_times_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    double value = crank_talk_oop_asFloat(self);
    double operandValue = crank_talk_oop_numberAsFloat(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromFloat(primContext->context, value * operandValue));
}

static void
crank_talk_Float_divide_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    double value = crank_talk_oop_asFloat(self);
    double operandValue = crank_talk_oop_numberAsFloat(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromFloat(primContext->context, value / operandValue));
}

static void
crank_talk_Float_equals_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    double value = crank_talk_oop_asFloat(self);
    double operandValue = crank_talk_oop_numberAsFloat(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromBoolean(primContext->context, value == operandValue));
}

static void
crank_talk_Float_notEquals_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    double value = crank_talk_oop_asFloat(self);
    double operandValue = crank_talk_oop_numberAsFloat(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromBoolean(primContext->context, value != operandValue));
}

static void
crank_talk_Float_lessThan_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    double value = crank_talk_oop_asFloat(self);
    double operandValue = crank_talk_oop_numberAsFloat(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromBoolean(primContext->context, value < operandValue));
}

static void
crank_talk_Float_lessOrEquals_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    double value = crank_talk_oop_asFloat(self);
    double operandValue = crank_talk_oop_numberAsFloat(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromBoolean(primContext->context, value <= operandValue));
}

static void
crank_talk_Float_greaterThan_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    double value = crank_talk_oop_asFloat(self);
    double operandValue = crank_talk_oop_numberAsFloat(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromBoolean(primContext->context, value > operandValue));
}

static void
crank_talk_Float_greaterOrEquals_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    double value = crank_talk_oop_asFloat(self);
    double operandValue = crank_talk_oop_numberAsFloat(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromBoolean(primContext->context, value >= operandValue));
}

static void
crank_talk_Float_exp_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 1) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];

    double value = crank_talk_oop_asFloat(self);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromFloat(primContext->context, exp(value)));
}

static void
crank_talk_Float_ln_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 1) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];

    double value = crank_talk_oop_asFloat(self);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromFloat(primContext->context, log(value)));
}

static void
crank_talk_Float_cos_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 1) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];

    double value = crank_talk_oop_asFloat(self);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromFloat(primContext->context, cos(value)));
}

static void
crank_talk_Float_sin_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 1) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];

    double value = crank_talk_oop_asFloat(self);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromFloat(primContext->context, sin(value)));
}

static void
crank_talk_Float_floor_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 1) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];

    double value = crank_talk_oop_asFloat(self);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_encodeSmallInteger(floor(value)));
}

static void
crank_talk_Float_ceiling_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 1) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];

    double value = crank_talk_oop_asFloat(self);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_encodeSmallInteger(ceil(value)));
}

static void
crank_talk_Float_truncated_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 1) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];

    double value = crank_talk_oop_asFloat(self);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_encodeSmallInteger((intptr_t)value));
}

static void
crank_talk_SmallInteger_printOn_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t stream = primContext->arguments[1];

    long long int value = (long long int)crank_talk_oop_decodeSmallInteger(self);
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "%lld", value);

    crank_talk_StringStream_insertCString(primContext->context, stream, buffer);
    return crank_talk_Primitive_return(primContext, self);
}

static void
crank_talk_SmallInteger_negated_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 1) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];

    intptr_t value = crank_talk_oop_decodeSmallInteger(self);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_encodeSmallInteger(-value));
}

static void
crank_talk_SmallInteger_add_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    if(!crank_talk_oop_isSmallInteger(operand)) return crank_talk_Primitive_fail(primContext);

    intptr_t value = crank_talk_oop_decodeSmallInteger(self);
    intptr_t operandValue = crank_talk_oop_decodeSmallInteger(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_encodeSmallInteger(value + operandValue));
}

static void
crank_talk_SmallInteger_minus_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    if(!crank_talk_oop_isSmallInteger(operand)) return crank_talk_Primitive_fail(primContext);

    intptr_t value = crank_talk_oop_decodeSmallInteger(self);
    intptr_t operandValue = crank_talk_oop_decodeSmallInteger(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_encodeSmallInteger(value - operandValue));
}

static void
crank_talk_SmallInteger_times_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    if(!crank_talk_oop_isSmallInteger(operand)) return crank_talk_Primitive_fail(primContext);

    intptr_t value = crank_talk_oop_decodeSmallInteger(self);
    intptr_t operandValue = crank_talk_oop_decodeSmallInteger(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_encodeSmallInteger(value * operandValue));
}

static void
crank_talk_SmallInteger_divide_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    if(!crank_talk_oop_isSmallInteger(operand)) return crank_talk_Primitive_fail(primContext);

    intptr_t value = crank_talk_oop_decodeSmallInteger(self);
    intptr_t operandValue = crank_talk_oop_decodeSmallInteger(operand);

    // Division by zero.
    if (operandValue == 0) return crank_talk_Primitive_fail(primContext);

    return crank_talk_Primitive_return(primContext, crank_talk_oop_encodeSmallInteger(value / operandValue));
}

static void
crank_talk_SmallInteger_modulo_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    if(!crank_talk_oop_isSmallInteger(operand)) return crank_talk_Primitive_fail(primContext);

    intptr_t value = crank_talk_oop_decodeSmallInteger(self);
    intptr_t operandValue = crank_talk_oop_decodeSmallInteger(operand);

    // Division by zero.
    if (operandValue == 0) return crank_talk_Primitive_fail(primContext);

    return crank_talk_Primitive_return(primContext, crank_talk_oop_encodeSmallInteger(value % operandValue));
}

static void
crank_talk_SmallInteger_divideFraction_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    if(!crank_talk_oop_isSmallInteger(operand)) return crank_talk_Primitive_fail(primContext);

    intptr_t value = crank_talk_oop_decodeSmallInteger(self);
    intptr_t operandValue = crank_talk_oop_decodeSmallInteger(operand);

    // Division by zero.
    if (operandValue == 0) return crank_talk_Primitive_fail(primContext);

    // Is the division exact?
    if (value % operandValue != 0) return crank_talk_Primitive_fail(primContext);

    return crank_talk_Primitive_return(primContext, crank_talk_oop_encodeSmallInteger(value / operandValue));
}

static void
crank_talk_SmallInteger_bitAnd_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    if(!crank_talk_oop_isSmallInteger(operand)) return crank_talk_Primitive_fail(primContext);

    intptr_t value = crank_talk_oop_decodeSmallInteger(self);
    intptr_t operandValue = crank_talk_oop_decodeSmallInteger(operand);

    return crank_talk_Primitive_return(primContext, crank_talk_oop_encodeSmallInteger(value & operandValue));
}

static void
crank_talk_SmallInteger_bitOr_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    if(!crank_talk_oop_isSmallInteger(operand)) return crank_talk_Primitive_fail(primContext);

    intptr_t value = crank_talk_oop_decodeSmallInteger(self);
    intptr_t operandValue = crank_talk_oop_decodeSmallInteger(operand);

    return crank_talk_Primitive_return(primContext, crank_talk_oop_encodeSmallInteger(value | operandValue));
}

static void
crank_talk_SmallInteger_bitXor_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    if(!crank_talk_oop_isSmallInteger(operand)) return crank_talk_Primitive_fail(primContext);

    intptr_t value = crank_talk_oop_decodeSmallInteger(self);
    intptr_t operandValue = crank_talk_oop_decodeSmallInteger(operand);

    return crank_talk_Primitive_return(primContext, crank_talk_oop_encodeSmallInteger(value ^ operandValue));
}

static void
crank_talk_SmallInteger_bitShift_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    if(!crank_talk_oop_isSmallInteger(operand)) return crank_talk_Primitive_fail(primContext);

    intptr_t value = crank_talk_oop_decodeSmallInteger(self);
    intptr_t operandValue = crank_talk_oop_decodeSmallInteger(operand);
    if(operandValue >= 0)
        return crank_talk_Primitive_return(primContext, crank_talk_oop_encodeSmallInteger(value << operandValue));
    else
        return crank_talk_Primitive_return(primContext, crank_talk_oop_encodeSmallInteger(value >> (-operandValue)));
}


static void
crank_talk_SmallInteger_equals_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    if(!crank_talk_oop_isSmallInteger(operand)) return crank_talk_Primitive_fail(primContext);

    intptr_t value = crank_talk_oop_decodeSmallInteger(self);
    intptr_t operandValue = crank_talk_oop_decodeSmallInteger(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromBoolean(primContext->context, value == operandValue));
}

static void
crank_talk_SmallInteger_notEquals_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    if(!crank_talk_oop_isSmallInteger(operand)) return crank_talk_Primitive_fail(primContext);

    intptr_t value = crank_talk_oop_decodeSmallInteger(self);
    intptr_t operandValue = crank_talk_oop_decodeSmallInteger(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromBoolean(primContext->context, value != operandValue));
}

static void
crank_talk_SmallInteger_lessThan_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    if(!crank_talk_oop_isSmallInteger(operand)) return crank_talk_Primitive_fail(primContext);

    intptr_t value = crank_talk_oop_decodeSmallInteger(self);
    intptr_t operandValue = crank_talk_oop_decodeSmallInteger(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromBoolean(primContext->context, value < operandValue));
}

static void
crank_talk_SmallInteger_lessOrEquals_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    if(!crank_talk_oop_isSmallInteger(operand)) return crank_talk_Primitive_fail(primContext);

    intptr_t value = crank_talk_oop_decodeSmallInteger(self);
    intptr_t operandValue = crank_talk_oop_decodeSmallInteger(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromBoolean(primContext->context, value <= operandValue));
}

static void
crank_talk_SmallInteger_greaterThan_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    if(!crank_talk_oop_isSmallInteger(operand)) return crank_talk_Primitive_fail(primContext);

    intptr_t value = crank_talk_oop_decodeSmallInteger(self);
    intptr_t operandValue = crank_talk_oop_decodeSmallInteger(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromBoolean(primContext->context, value > operandValue));
}

static void
crank_talk_SmallInteger_greaterOrEquals_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 2) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    crank_talk_oop_t operand = primContext->arguments[1];

    if(!crank_talk_oop_isSmallInteger(operand)) return crank_talk_Primitive_fail(primContext);

    intptr_t value = crank_talk_oop_decodeSmallInteger(self);
    intptr_t operandValue = crank_talk_oop_decodeSmallInteger(operand);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_fromBoolean(primContext->context, value >= operandValue));
}

static void
crank_talk_SmallInteger_hashMultiply_primitive(crank_talk_PrimitiveContext_t *primContext)
{
    if(primContext->argumentCount < 1) return crank_talk_Primitive_fail(primContext);
    crank_talk_oop_t self = primContext->arguments[0];
    intptr_t value = crank_talk_oop_decodeSmallInteger(self);

    intptr_t hashValue = (value * 1664525) & ((1<<28) - 1);
    return crank_talk_Primitive_return(primContext, crank_talk_oop_encodeSmallInteger(hashValue));

}

void
crank_talk_registerNumbersPrimitives(crank_talk_VMContext_t* context)
{
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.NumberClass, "asFloat", 1, "Number::asFloat", crank_talk_Number_asFloat_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.CharacterClass, "asInteger", 1, "Character::asInteger", crank_talk_Character_asInteger_primitive);

    crank_talk_createAndSetPrimitiveMethod(context, context->roots.CharacterClass, "=", 2, "Character::=", crank_talk_Character_equals_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.CharacterClass, "<", 2, "Character::<", crank_talk_Character_lessThan_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.CharacterClass, ">", 2, "Character::>", crank_talk_Character_greaterThan_primitive);
    
    crank_talk_createAndSetPrimitiveMethod(context, (crank_talk_oop_t)crank_talk_oop_getClass(context, context->roots.FloatClass), "parseString:", 2, "Float::parseString:", crank_talk_Float_parseString_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, (crank_talk_oop_t)crank_talk_oop_getClass(context, context->roots.FloatClass), "infinity", 1, "Float::infinity", crank_talk_Float_infinity_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, (crank_talk_oop_t)crank_talk_oop_getClass(context, context->roots.FloatClass), "negativeInfinity", 1, "Float::negativeInfinity", crank_talk_Float_negativeInfinity_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.FloatClass, "printOn:", 2, "Float::printOn:", crank_talk_Float_printOn_primitive);

    crank_talk_createAndSetPrimitiveMethod(context, context->roots.FloatClass, "negated", 1, "Float::negated", crank_talk_Float_negated_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.FloatClass, "sqrt",    1, "Float::sqrt", crank_talk_Float_sqrt_primitive);

    crank_talk_createAndSetPrimitiveMethod(context, context->roots.FloatClass, "+", 2, "Float::+", crank_talk_Float_add_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.FloatClass, "-", 2, "Float::-", crank_talk_Float_minus_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.FloatClass, "*", 2, "Float::*", crank_talk_Float_times_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.FloatClass, "/", 2, "Float::/", crank_talk_Float_divide_primitive);

    crank_talk_createAndSetPrimitiveMethod(context, context->roots.FloatClass, "=",  2, "Float::=",  crank_talk_Float_equals_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.FloatClass, "~=", 2, "Float::~=", crank_talk_Float_notEquals_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.FloatClass, "<",  2, "Float::<",  crank_talk_Float_lessThan_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.FloatClass, "<=", 2, "Float::<=", crank_talk_Float_lessOrEquals_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.FloatClass, ">",  2, "Float::>",  crank_talk_Float_greaterThan_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.FloatClass, ">=", 2, "Float::>=", crank_talk_Float_greaterOrEquals_primitive);

    crank_talk_createAndSetPrimitiveMethod(context, context->roots.FloatClass, "exp", 1, "Float::exp", crank_talk_Float_exp_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.FloatClass, "ln",  1, "Float::ln",  crank_talk_Float_ln_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.FloatClass, "cos", 1, "Float::cos", crank_talk_Float_cos_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.FloatClass, "sin", 1, "Float::sin", crank_talk_Float_sin_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.FloatClass, "floor", 1, "Float::floor", crank_talk_Float_floor_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.FloatClass, "ceiling", 1, "Float::ceiling", crank_talk_Float_ceiling_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.FloatClass, "truncated", 1, "Float::truncated", crank_talk_Float_truncated_primitive);
    
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.SmallIntegerClass, "printOn:", 2, "SmallInteger::printOn:", crank_talk_SmallInteger_printOn_primitive);

    crank_talk_createAndSetPrimitiveMethod(context, context->roots.SmallIntegerClass, "negated", 1, "SmallInteger::negated", crank_talk_SmallInteger_negated_primitive);

    crank_talk_createAndSetPrimitiveMethod(context, context->roots.SmallIntegerClass, "+", 2,  "SmallInteger::+",  crank_talk_SmallInteger_add_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.SmallIntegerClass, "-", 2,  "SmallInteger::-",  crank_talk_SmallInteger_minus_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.SmallIntegerClass, "*", 2,  "SmallInteger::*",  crank_talk_SmallInteger_times_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.SmallIntegerClass, "//", 2, "SmallInteger:://", crank_talk_SmallInteger_divide_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.SmallIntegerClass, "\\\\", 2, "SmallInteger::\\\\", crank_talk_SmallInteger_modulo_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.SmallIntegerClass, "/", 2,  "SmallInteger::/",  crank_talk_SmallInteger_divideFraction_primitive);

    crank_talk_createAndSetPrimitiveMethod(context, context->roots.SmallIntegerClass, "bitAnd:", 2, "SmallInteger::bitAnd:",  crank_talk_SmallInteger_bitAnd_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.SmallIntegerClass, "bitOr:", 2, "SmallInteger::bitOr:",  crank_talk_SmallInteger_bitOr_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.SmallIntegerClass, "bitXor:", 2, "SmallInteger::bitXor:",  crank_talk_SmallInteger_bitXor_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.SmallIntegerClass, "bitShift:", 2, "SmallInteger::bitXor:",  crank_talk_SmallInteger_bitShift_primitive);
    
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.SmallIntegerClass, "=",  2, "SmallInteger::=",  crank_talk_SmallInteger_equals_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.SmallIntegerClass, "~=", 2, "SmallInteger::~=", crank_talk_SmallInteger_notEquals_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.SmallIntegerClass, "<",  2, "SmallInteger::<",  crank_talk_SmallInteger_lessThan_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.SmallIntegerClass, "<=", 2, "SmallInteger::<=", crank_talk_SmallInteger_lessOrEquals_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.SmallIntegerClass, ">",  2, "SmallInteger::>",  crank_talk_SmallInteger_greaterThan_primitive);
    crank_talk_createAndSetPrimitiveMethod(context, context->roots.SmallIntegerClass, ">=", 2, "SmallInteger::>=", crank_talk_SmallInteger_greaterOrEquals_primitive);

    crank_talk_createAndSetPrimitiveMethod(context, context->roots.SmallIntegerClass, "hashMultiply", 1,  "SmallInteger::hashMultiply",  crank_talk_SmallInteger_hashMultiply_primitive);
}
