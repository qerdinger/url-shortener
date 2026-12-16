FROM public.ecr.aws/lambda/python:3.13

COPY register_svc/ ${LAMBDA_TASK_ROOT}/register_svc/
CMD ["register_svc.app.handler"]
