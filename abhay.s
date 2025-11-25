	.file	"abhay.c"
	.text
	.globl	util                            # -- Begin function util
	.p2align	2
	.type	util,@function
util:                                   # @util
	.cfi_startproc
# %bb.0:
	mov	r0, 30
	ret	
.Lfunc_end0:
	.size	util, .Lfunc_end0-util
	.cfi_endproc
                                        # -- End function
	.ident	"clang version 22.0.0git (https://github.com/llvm/llvm-project.git eeca6168428a9e3cee2d0c2800f5d862c5294d20)"
	.section	".note.GNU-stack","",@progbits
