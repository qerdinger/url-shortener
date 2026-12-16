FROM public.ecr.aws/lambda/python:3.13

COPY goto_svc/ ${LAMBDA_TASK_ROOT}/goto_svc/
CMD ["goto_svc.app.handler"]
