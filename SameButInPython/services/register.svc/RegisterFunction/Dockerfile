FROM public.ecr.aws/lambda/python:3.13

COPY requirements.txt ${LAMBDA_TASK_ROOT}/
RUN pip install --no-cache-dir -r requirements.txt

COPY register ${LAMBDA_TASK_ROOT}/register/
# Command can be overwritten by providing a different command in the template directly.
CMD ["register.app.handler"]
